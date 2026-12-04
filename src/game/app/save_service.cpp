#include "save_service.h"

Result<void> SaveService::save(SaveSlot slot, const GameState& game_state) {
    const auto dto = m_mapper.to_dto(game_state, m_content);
    if (const auto* error = std::get_if<Error>(&dto)) {
        return *error;
    }
    auto bytes = m_codec.encode(std::get<SaveGameDTO>(dto));
    if (const auto* error = std::get_if<Error>(&bytes)) {
        return *error;
    }
    return m_store.write_replace(slot, std::get<std::vector<std::byte>>(bytes));
}

Result<LoadCandidate> SaveService::load_candidate(SaveSlot slot) {
    auto bytes = m_store.read(slot);
    if (const auto* error = std::get_if<Error>(&bytes)) {
        return *error;
    }
    const auto document = m_codec.decode_document(std::get<std::vector<std::byte>>(bytes));
    if (const auto* error = std::get_if<Error>(&document)) {
        return *error;
    }
    const auto dto = m_codec.decode_current(std::get<SaveDocument>(document));
    if (const auto* error = std::get_if<Error>(&dto)) {
        return *error;
    }
    auto state = m_mapper.from_dto(std::get<SaveGameDTO>(dto), m_content);
    if (const auto* error = std::get_if<Error>(&state)) {
        return *error;
    }
    const auto& saved = std::get<SaveGameDTO>(dto);
    auto        metadata = SaveMetadata{
        .m_slot = slot,
        .m_saved_at = std::chrono::sys_seconds{std::chrono::seconds{saved.m_saved_at_unix_seconds}},
        .m_profile_id = saved.m_player.m_profile_id,
        .m_highest_completed = FloorNumber{
            saved.m_progression.m_highest_completed
        }
    };
    return LoadCandidate{
        .m_state = std::get<GameState>(std::move(state)),
        .m_metadata = std::move(metadata),
        .m_content_version = saved.m_content_version
    };
}

Result<std::vector<SaveSlotInfo>> SaveService::slots() {
    const auto listed = m_store.list();
    if (const auto* error = std::get_if<Error>(&listed)) {
        return *error;
    }
    std::vector<SaveSlotInfo> result;
    for (const auto slot : std::get<std::vector<SaveSlot>>(listed)) {
        auto bytes = m_store.read(slot);
        if (const auto* error = std::get_if<Error>(&bytes)) {
            result.push_back(
                SaveSlotInfo{
                    .m_slot = slot,
                    .m_metadata = {},
                    .m_error = *error
                }
            );
            continue;
        }
        auto metadata = m_codec.read_metadata(slot, std::get<std::vector<std::byte>>(bytes));
        if (const auto* error = std::get_if<Error>(&metadata)) {
            result.push_back(
                SaveSlotInfo{
                    .m_slot = slot,
                    .m_metadata = {},
                    .m_error = *error
                }
            );
        } else {
            result.push_back(
                SaveSlotInfo{
                    .m_slot = slot,
                    .m_metadata = std::get<SaveMetadata>(std::move(metadata)),
                    .m_error = {}
                }
            );
        }
    }
    return result;
}

Result<void> SaveService::erase(SaveSlot slot) {
    return m_store.erase(slot);
}