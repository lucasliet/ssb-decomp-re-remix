#ifndef _GMREMIXPANELRULES_H_
#define _GMREMIXPANELRULES_H_

/**
 * Checks if a CPU in a guarded 1P mode should keep its character select settings.
 * @param player CPU port.
 * @param coop_player Selected co-op port, or -1 when no co-op run is active.
 * @param is_enemy Whether the run assigned an enemy to the port.
 * @return Nonzero for the selected co-op ally.
 */
static inline int gmRemixPanelIsSelectedCpuAlly(int player, int coop_player, int is_enemy)
{
    return (coop_player >= 0) && (player == coop_player) && !is_enemy;
}

#endif
