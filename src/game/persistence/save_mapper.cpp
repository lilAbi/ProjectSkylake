#include "save_mapper.h"

Result<SaveGameDTO> SaveMapper::to_dto(const GameState&, const ContentCatalog&) const {
}

Result<GameState> SaveMapper::from_dto(const SaveGameDTO&, const ContentCatalog&) const {
}

void SaveMapper::require(bool condition, const char* message) {
}

template <std::size_t N>
std::size_t SaveMapper::index_of(const std::array<std::string_view, N>& names, const std::string& name) {
}

std::string SaveMapper::hex_seed(Seed seed) {
}

Seed SaveMapper::parse_seed(const std::string& text) {
}

GenerationDTO SaveMapper::pack_generation(const GenerationMetadata& metadata) {
}

GenerationMetadata SaveMapper::unpack_generation(const GenerationDTO& dto) {
}

std::map<std::string, std::int64_t> SaveMapper::pack_resources(const ResourceBundle& bundle) {
}

ResourceBundle SaveMapper::unpack_resources(const std::map<std::string, std::int64_t>& amounts) {
}

StatModifierDTO SaveMapper::pack_modifier(const StatModifier& modifier) {
}

StatModifier SaveMapper::unpack_modifier(const StatModifierDTO& dto) {
}

void SaveMapper::validate_resources(const ResourceBundle& resources, const ContentCatalog& content) {
}

void SaveMapper::validate_state(const GameState& state, const ContentCatalog& content) {
}