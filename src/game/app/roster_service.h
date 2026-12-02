#ifndef PROJECTSKYLAKE_ROSTER_SERVICE_H
#define PROJECTSKYLAKE_ROSTER_SERVICE_H

#include "views.h"

struct ServiceContext;

// Builds roster views and validates team changes against the active profile.
class RosterService {
public:
    // Borrows the shared context used to access the active game state.
    explicit RosterService(ServiceContext& context) : m_context(context) {};
    // Uses default destruction for the roster service.
    ~RosterService() = default;
    // Builds a summary of owned characters and teams for display.
    [[nodiscard]] RosterView                   get_roster_view() const;
    // Builds a detailed character view or reports a missing character.
    [[nodiscard]] Result<CharacterDetailsView> get_detailed_character_view(CharacterID character_id) const;
    // Creates a named team with the requested number of slots.
    Result<TeamID>                             create_team(std::string name, std::int32_t slots);
    // Changes the name of an existing team.
    Result<void>                               rename_team(TeamID team_id, std::string name);
    // Assigns a character to a team slot or clears the slot when no ID is supplied.
    Result<void>                               set_team_member(TeamID team_id, std::int32_t slot, std::optional<CharacterID> character_id);
    // Removes a team after checking its activity reservations.
    Result<void>                               delete_team(TeamID team_id);

private:
    //todo: might not be needed
    // Installs the staged team state, advances the revision, and queues a roster notification.
    void commit_teams(const ServiceContext& context, TeamState& new_team_state);
    // Checks whether the team is reserved by an activity.
    bool is_team_busy(const ServiceContext& context, const Team& team_state);
    // Checks whether any member of the team is reserved by an activity.
    bool is_team_member_busy(const ServiceContext& context, const Team& team_state);

private:
    ServiceContext& m_context;
};

#endif //PROJECTSKYLAKE_ROSTER_SERVICE_H
