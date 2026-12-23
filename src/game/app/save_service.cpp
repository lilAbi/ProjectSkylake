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
    const auto& saved = std::get<SaveGameDTO>(dto);
    auto state = m_mapper.from_dto(saved, m_content);
    if (const auto* error = std::get_if<Error>(&state)) {
        return *error;
    }
    return LoadCandidate{
        .m_state = std::get<GameState>(std::move(state)),
        .m_metadata = SaveMetadata::from_dto(slot, saved),
        .m_content_version = saved.m_content_version
    };
}

Result<std::vector<SaveSlotInfo>> SaveService::slots() {
    const auto listed = m_store.list();
    if (const auto* error = std::get_if<Error>(&listed)) {
        return *error;
    }
    std::vector<SaveSlotInfo> result;
    // Use the same validation as Load. Inspect one candidate at a time without
    // activating it. The selected file is read again in case it changed.
    for (const auto slot : std::get<std::vector<SaveSlot>>(listed)) {
        auto candidate = load_candidate(slot);
        if (const auto* error = std::get_if<Error>(&candidate)) {
            result.push_back({.m_slot = slot, .m_metadata = {}, .m_error = *error});
        } else {
            result.push_back({
                .m_slot = slot,
                .m_metadata = std::get<LoadCandidate>(std::move(candidate)).m_metadata,
                .m_error = {}
            });
        }
    }
    return result;
}

Result<void> SaveService::erase(SaveSlot slot) {
    return m_store.erase(slot);
}