#ifndef PROJECTSKYLAKE_FILESYSTEMSAVESTORE_H
#define PROJECTSKYLAKE_FILESYSTEMSAVESTORE_H

#include "save_store.h"

#include <filesystem>

// The Godot adapter passes a globalized user:// directory to this C++ store.
// Single runtime writer. Slot 0..99; writes replace via a temporary sibling.
class FilesystemSaveStore final : public ISaveStore {
public:
    explicit FilesystemSaveStore(std::filesystem::path directory) : m_directory(std::move(directory)) {}
    Result<std::vector<std::byte>> read(SaveSlot slot) override;
    Result<void>                   write_replace(SaveSlot slot, std::span<const std::byte> buffer) override;
    Result<void>                   erase(SaveSlot slot) override;
    Result<std::vector<SaveSlot>>  list() const override;

private:
    std::filesystem::path path(SaveSlot slot) const;
    bool                  valid_slot(SaveSlot slot);

private:
    std::filesystem::path m_directory;
    const std::size_t     m_maximum_save_bytes = 16 * 1024 * 1024;
};

#endif //PROJECTSKYLAKE_FILESYSTEMSAVESTORE_H
