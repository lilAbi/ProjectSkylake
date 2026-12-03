#include "skills.h"

#include <map>
#include <queue>

Result<void> SkillTree::validate() const {
    std::map<SkillNodeID, std::size_t> incoming;
    std::map<SkillNodeID, std::vector<SkillNodeID>> outgoing;
    for (const auto& node : m_nodes) {
        if (node.m_id.m_value <= 0 || node.m_ability.m_value.empty() || node.m_point_cost < 0 || !incoming.emplace(node.m_id, node.m_prerequisites.size()).second) {
            return Error{
                .m_code = Error_code::invalid_content,
                .m_message = "Invalid or duplicate skill node."
            };
        }
    }
    for (const auto& node : m_nodes) {
        std::set<SkillNodeID> unique;
        for (const auto prerequisite : node.m_prerequisites) {
            if (!incoming.contains(prerequisite) || !unique.insert(prerequisite).second) {
                return Error{
                    .m_code = Error_code::invalid_content,
                    .m_message = "Missing or duplicate skill prerequisite."
                };
            }
            outgoing[prerequisite].push_back(node.m_id);
        }
    }
    std::queue<SkillNodeID> ready;
    for (const auto& [id, count] : incoming) {
        if (count == 0) {
            ready.push(id);
        }
    }
    std::size_t visited = 0;
    while (!ready.empty()) {
        const auto id = ready.front();
        ready.pop();
        ++visited;
        for (const auto next : outgoing[id]) {
            if (--incoming.at(next) == 0) {
                ready.push(next);
            }
        }
    }
    if (visited != m_nodes.size()) {
        return Error{
            .m_code = Error_code::invalid_content,
            .m_message = "Skill prerequisites contain a cycle."
        };
    }
    return std::monostate{};
}