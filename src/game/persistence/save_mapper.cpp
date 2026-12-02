#include "save_mapper.h"

Result<SaveGameDTO> SaveMapper::to_dto(const GameState&, const ContentCatalog&) const {
}

Result<GameState> SaveMapper::from_dto(const SaveGameDTO&, const ContentCatalog&) const {
}

void SaveMapper::require(bool condition, const char* message) {
    if (!condition) {
        throw Error{
            .m_code = Error_code::corrupt_save,
            .m_message = message
        };
    }
}

template <std::size_t N>
std::size_t SaveMapper::index_of(const std::array<std::string_view, N>& names, const std::string& name) {
    const auto found = std::find(names.begin(), names.end(), name);
    this->require(found != names.end(), "Unknown saved enum name.");
    return static_cast<std::size_t>(found - names.begin());
}

std::string SaveMapper::hex_seed(Seed seed) {
    char       buffer[16];
    const auto result = std::to_chars(buffer, buffer + sizeof(buffer), seed.m_value, 16);
    return std::string(buffer, result.ptr);
}

Seed SaveMapper::parse_seed(const std::string& text) {
    this->require(!text.empty() && text.size() <= 16, "Invalid saved seed.");
    std::uint64_t seed{};
    const auto    result = std::from_chars(text.data(), text.data() + text.size(), seed, 16);
    this->require((result.ec == std::errc{}) && (result.ptr == text.data() + text.size()), "Invalid saved seed.");
    return Seed{seed};
}

GenerationDTO SaveMapper::pack_generation(const GenerationMetadata& metadata) {
    return GenerationDTO{
        .m_seed_hex = this->hex_seed(metadata.m_seed),
        .m_content_version = metadata.m_content_version,
        .m_generator_version = metadata.m_generator_version
    };
}

GenerationMetadata SaveMapper::unpack_generation(const GenerationDTO& dto) {
    return GenerationMetadata{
        .m_seed = this->parse_seed(dto.m_seed_hex),
        .m_generator_version = dto.m_generator_version,
        .m_content_version = dto.m_content_version
    };
}

std::map<std::string, std::int64_t> SaveMapper::pack_resources(const ResourceBundle& bundle) {
    std::map<std::string, std::int64_t> result;
    for (const auto& [id, amount] : bundle.m_amounts) {
        result.emplace(id.m_value, amount);
    }
    return result;
}

ResourceBundle SaveMapper::unpack_resources(const std::map<std::string, std::int64_t>& amounts) {
    ResourceBundle result;
    for (const auto& [id, amount] : amounts) {
        result.m_amounts.emplace(ResourceID{id}, amount);
    }
    return result;
}

StatModifierDTO SaveMapper::pack_modifier(const StatModifier& modifier) {
    this->require(
        static_cast<std::size_t>(modifier.m_stat) < stat_names.size() && static_cast<std::size_t>(modifier.m_operation) < operation_names.size(),
        "Invalid modifier enum."
    );
    return StatModifierDTO{
        .m_stat = std::string(stat_names[static_cast<std::size_t>(modifier.m_stat)]),
        .m_operation = std::string(operation_names[static_cast<std::size_t>(modifier.m_operation)]),
        .m_source_kind = modifier.m_source.m_kind,
        .m_source_key = modifier.m_source.m_stable_key,
        .m_value = modifier.m_value,
        .m_priority = modifier.m_priority
    };
}

StatModifier SaveMapper::unpack_modifier(const StatModifierDTO& dto) {
    return StatModifier{
        .m_stat = static_cast<Stat_type>(this->index_of(stat_names, dto.m_stat)),
        .m_operation = static_cast<Modifier_operation>(this->index_of(operation_names, dto.m_operation)),
        .m_value = dto.m_value,
        .m_priority = dto.m_priority,
        .m_source = {
            .m_kind = dto.m_source_kind,
            .m_stable_key = dto.m_source_key
        }
    };
}

void SaveMapper::validate_resources(const ResourceBundle& resources, const ContentCatalog& content) {
    for (const auto& [id, amount] : resources.m_amounts) {
        this->require(content.find(id) && amount >= 0, "Unknown resource or negative saved amount.");
    }
}

void SaveMapper::validate_state(const GameState& state, const ContentCatalog& content) {

}