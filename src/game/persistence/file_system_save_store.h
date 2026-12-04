#ifndef PROJECTSKYLAKE_FILESYSTEMSAVESTORE_H
#define PROJECTSKYLAKE_FILESYSTEMSAVESTORE_H

#include "save_store.h"

#include <filesystem>

// The Godot adapter passes a globalized user:// directory to this C++ store.
// Single runtime writer. Slot 0..99; writes replace via a temporary sibling.
// Stores save slots as files under the configured save directory.
class FilesystemSaveStore final : public ISaveStore {
public:
    FilesystemSaveStore();
    // Stores the directory used for all slot paths.
    //explicit FilesystemSaveStore(std::filesystem::path directory) : m_directory(std::move(directory)) {}
    // Reads the byte buffer stored in the specified slot.
    Result<std::vector<std::byte>> read(SaveSlot slot) override;
    // Writes the supplied bytes and replaces the previous value of the slot.
    Result<void>                   write_replace(SaveSlot slot, std::span<const std::byte> buffer) override;
    // Removes the saved bytes for the specified slot.
    Result<void>                   erase(SaveSlot slot) override;
    // Lists the slots present in the save store.
    Result<std::vector<SaveSlot>>  list() const override;

private:
    // Resolves the filesystem path for the numbered slot.
    std::filesystem::path path(SaveSlot slot) const;
    // Checks whether the slot number falls within the supported range.
    bool                  valid_slot(SaveSlot slot);

private:
    std::filesystem::path m_directory;
    const std::size_t     m_maximum_save_bytes = 16 * 1024 * 1024;
};

#endif //PROJECTSKYLAKE_FILESYSTEMSAVESTORE_H
