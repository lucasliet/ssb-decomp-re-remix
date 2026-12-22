#ifndef _SC1PCOOPRULES_H_
#define _SC1PCOOPRULES_H_

#ifdef PORT

/*
 * Rules of the port's Classic Co-op (docs/classic_coop.md), kept apart so the headless unit tests (tests/remix) run them.
 */

/**
 * Team attack flag of a 1P battle stage. The stage tables turn it on, which lets the co-op partners (both on team 0) hit each
 * other, so in a co-op run the Co-op Friendly Fire setting decides instead.
 *
 * @param is_coop_active Non-zero while a co-op partner plays the run.
 * @param is_friendly_fire Non-zero when the Co-op Friendly Fire setting is on.
 * @param stage_team_attack Team attack flag of the stage table.
 * @return Team attack flag for the battle.
 */
extern int sc1PCoopRulesTeamAttack(int is_coop_active, int is_friendly_fire, int stage_team_attack);

#endif

#endif
