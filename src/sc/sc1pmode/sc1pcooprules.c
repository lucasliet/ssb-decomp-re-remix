#ifdef PORT

#include "sc/sc1pmode/sc1pcooprules.h"

int sc1PCoopRulesTeamAttack(int is_coop_active, int is_friendly_fire, int stage_team_attack)
{
    if (is_coop_active == 0)
    {
        return stage_team_attack;
    }
    return (is_friendly_fire != 0) ? 1 : 0;
}

#endif
