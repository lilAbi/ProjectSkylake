#include "file_system_save_store.h"

#include "godot_cpp/classes/project_settings.hpp"

#include <fstream>
#ifdef _WIN32
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <windows.h>
#endif

FilesystemSaveStore::FilesystemSaveStore() {
    const auto directory = godot::ProjectSettings::get_singleton()->globalize_path("user://saves").utf8();
    m_directory = std::filesystem::path(directory.ptr());
}

Result<std::vector<std::byte>> FilesystemSaveStore::read(const SaveSlot slot) {
    //validate save slot
    if (!this->valid_slot(slot)) {
        return Error{
            .m_code = Error_code::invalid_argument,
            .m_message = "Save slot must be between 0 and 99."
        };
    }
    // load save file and validate
    std::error_code error_code;
    const auto      save_file_size = std::filesystem::file_size(path(slot), error_code);
    if (error_code) {
        return Error{
            .m_code = error_code == std::errc::no_such_file_or_directory ? Error_code::not_found : Error_code::io_failure,
            .m_message = error_code.message()
        };
    }
    if (save_file_size == 0 || save_file_size > m_maximum_save_bytes) {
        return Error{
            .m_code = Error_code::corrupt_save,
            .m_message = "Save is empty or too large."
        };
    }
    std::vector<std::byte> buffer(static_cast<std::size_t>(save_file_size));
    std::ifstream save_file_stream(path(slot), std::ios::binary);
    save_file_stream.read(reinterpret_cast<char*>(buffer.data()), static_cast<std::streamsize>(buffer.size()));
    if (!save_file_stream || save_file_stream.peek() != std::char_traits<char>::eof()) {
        return Error{
            .m_code = Error_code::io_failure,
            .m_message = "Could not read the complete save."
        };
    }
    return buffer;
}

Result<void> FilesystemSaveStore::write_replace(SaveSlot slot, std::span<const std::byte> buffer) {
    if (!valid_slot(slot) || buffer.empty() || buffer.size() > m_maximum_save_bytes) {
        return Error{
            .m_code = Error_code::invalid_argument,
            .m_message = "Invalid save slot or byte count."
        };
    }
    std::error_code error_code;
    std::filesystem::create_directories(m_directory, error_code);
    if (error_code) {
        return Error{
            .m_code = Error_code::io_failure,
            .m_message = error_code.message()
        };
    }
    const auto destination = path(slot);
    auto temporary = path(slot);
    temporary += ".tmp";
    {
        std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
        file.write(reinterpret_cast<const char*>(buffer.data()), static_cast<std::streamsize>(buffer.size()));
        file.flush();
        file.close();
        if (!file) {
            std::filesystem::remove(temporary, error_code);
            return Error{
                .m_code = Error_code::io_failure,
                .m_message = "Could not write the save's temporary file."
            };
        }
    }
#ifdef _WIN32
    if (!MoveFileExW(temporary.c_str(), destination.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        const auto message = std::system_category().message(static_cast<int>(GetLastError()));
        std::filesystem::remove(temporary, error_code);
        return Error{
            .m_code = Error_code::io_failure,
            .m_message = message
        };
    }
#else
    std::filesystem::rename(temporary, destination, error_code);
    if (error_code) {
        const auto message = error_code.message();
        std::filesystem::remove(temporary, error_code);
        return Error{
            .m_code = Error_code::io_failure,
            .m_message = message
        };
    }
#endif
    return std::monostate{};
}

Result<void> FilesystemSaveStore::erase(const SaveSlot slot) {
    if (!valid_slot(slot)) {
        return Error{
            .m_code = Error_code::invalid_argument,
            .m_message = "Invalid save slot."
        };
    }
    std::error_code error_code;
    const auto removed = std::filesystem::remove(path(slot), error_code);
    if (error_code) {
        return Error{
            .m_code = Error_code::io_failure,
            .m_message = error_code.message()
        };
    }
    if (!removed) {
        return Error{
            .m_code = Error_code::not_found,
            .m_message = "Save slot does not exist."
        };
    }
    return std::monostate{};
}

Result<std::vector<SaveSlot>> FilesystemSaveStore::list() const {
    std::vector<SaveSlot> result;
    for (std::int32_t index = 0; index < 100; ++index) {
        std::error_code error_code;
        const auto exists = std::filesystem::exists(path(SaveSlot{index}), error_code);
        if (error_code) {
            return Error{
                .m_code = Error_code::io_failure,
                .m_message = error_code.message()
            };
        }
        if (exists) {
            result.push_back(SaveSlot{index});
        }
    }
    return result;
}

std::filesystem::path FilesystemSaveStore::path(const SaveSlot slot) const {
    return m_directory / ("slot-" + std::to_string(slot.m_value) + ".json");
}

bool FilesystemSaveStore::valid_slot(const SaveSlot slot) {
    return slot.m_value >= 0 && slot.m_value < 100;
}
