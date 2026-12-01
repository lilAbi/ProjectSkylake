#ifndef PROJECTSKYLAKE_JSON_SAVE_CODEC_H
#define PROJECTSKYLAKE_JSON_SAVE_CODEC_H

#include "save_codec.h"
#include "nlohmann/json.hpp"

// Schema 1. Unknown schema/content versions are rejected until migrations exist.
class JSONSaveCodec final : public ISaveCodec {
public:
    Result<std::vector<std::byte>> encode(const SaveGameDTO& dto) override;
    Result<SaveDocument>           decode_document(std::span<const std::byte> bytes) override;
    Result<SaveGameDTO>            decode_current(const SaveDocument& document) override;
    Result<SaveMetadata>           read_metadata(SaveSlot slot, std::span<const std::byte> bytes) override;

private:
    nlohmann::json parse_save(const std::string& text);
    void           validate_numbers(const nlohmann::json& value, const std::string& field = {});

private:
    std::size_t m_maximum_save_bytes = 16 * 1024 * 1024;
};

#endif //PROJECTSKYLAKE_JSON_SAVE_CODEC_H
