#ifndef PROJECTSKYLAKE_JSON_SAVE_CODEC_H
#define PROJECTSKYLAKE_JSON_SAVE_CODEC_H

#include "save_codec.h"
#include "nlohmann/json.hpp"

// Schema 1. Unknown schema/content versions are rejected until migrations exist.
// Converts save DTOs to and from JSON and supports reading slot metadata.
class JSONSaveCodec final : public ISaveCodec {
public:
    // Serializes the save DTO into bytes.
    Result<std::vector<std::byte>> encode(const SaveGameDTO& dto) override;
    // Parses the byte buffer into a versioned save document.
    Result<SaveDocument>           decode_document(std::span<const std::byte> bytes) override;
    // Converts a document in the current schema to a save DTO.
    Result<SaveGameDTO>            decode_current(const SaveDocument& document) override;
    // Extracts metadata for the specified slot from its stored bytes.
    Result<SaveMetadata>           read_metadata(SaveSlot slot, std::span<const std::byte> bytes) override;

private:
    // Parses JSON while rejecting duplicate object keys and excessive nesting.
    nlohmann::json parse_save(const std::string& text);
    // Checks JSON numeric values before conversion to the save DTO.
    void           validate_numbers(const nlohmann::json& value, const std::string& field = {});

private:
    std::size_t m_maximum_save_bytes = 16 * 1024 * 1024;
};

#endif //PROJECTSKYLAKE_JSON_SAVE_CODEC_H
