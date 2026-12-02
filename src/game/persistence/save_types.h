#ifndef PROJECTSKYLAKE_SAVE_TYPES_H
#define PROJECTSKYLAKE_SAVE_TYPES_H

#include "game/core/types.h"
#include "game/state/game_state.h"
#include "game/core/results.h"

#include <vector>
#include <chrono>
#include <map>

// Identifies the save's format, schema, content version, and codec.
struct SaveHeader {
    std::uint32_t m_format_version{1};
    std::uint32_t m_schema_version{1};
    std::string   m_content_version;
    std::string   m_codec;
};

// Pairs the save header with the encoded payload bytes.
struct SaveEnvelope {
    SaveHeader             m_header;
    std::vector<std::byte> m_payload;
};

// Carries the profile and progression summary needed by a save-slot listing.
struct SaveMetadata {
    SaveSlot                 m_slot;
    std::chrono::sys_seconds m_saved_at;
    std::string              m_profile_id;
    FloorNumber              m_highest_completed;
};

// Reports one slot's metadata or the error encountered while reading it.
struct SaveSlotInfo {
    SaveSlot                    m_slot;
    std::optional<SaveMetadata> m_metadata;
    std::optional<Error>        m_error;
};

// Holds versioned canonical sections for decoding or migration.
struct SaveDocument {
    std::uint32_t                      m_schema_version{1};
    std::map<std::string, std::string> m_canonical_sections;
};

// Holds a reconstructed game state and its metadata before it becomes active.
struct LoadCandidate {
    GameState    m_state;
    SaveMetadata m_metadata;
    std::string  m_content_version;
};

#endif //PROJECTSKYLAKE_SAVE_TYPES_H
