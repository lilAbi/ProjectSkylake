#ifndef PROJECTSKYLAKE_SAVE_CODEC_H
#define PROJECTSKYLAKE_SAVE_CODEC_H

#include "dto.h"
#include "save_types.h"
#include "game/core/results.h"
#include "game/core/types.h"

#include <span>

// Defines serialization between save DTOs, parsed documents, and byte buffers.
class ISaveCodec {
public:
    // Allows destruction through the base interface.
    virtual ~ISaveCodec() = default;
    // Serializes the save DTO into bytes.
    virtual Result<std::vector<std::byte>> encode(const SaveGameDTO&) = 0;
    // Parses the byte buffer into a versioned save document.
    virtual Result<SaveDocument>           decode_document(std::span<const std::byte>) = 0;
    // Converts a document in the current schema to a save DTO.
    virtual Result<SaveGameDTO>            decode_current(const SaveDocument&) = 0;
    // Extracts metadata for the specified slot from its stored bytes.
    virtual Result<SaveMetadata>           read_metadata(SaveSlot, std::span<const std::byte>) = 0;
};

#endif //PROJECTSKYLAKE_SAVE_CODEC_H
