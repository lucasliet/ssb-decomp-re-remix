/**
 * gmremixpanel.c - match-side reader of the Remix CSS panel registry (port/remix/remix_player_panel.h).
 */

#if defined(PORT) && defined(REGION_REMIX)

#include <sc/scmanager.h>
#include <sc/sctypes.h>
#include <sc/sc1pmode/sc1pmanager.h>
#include "gm/gmremixpanel.h"
#include "gm/gmremixpanelrules.h"
#include "gm/gmremixtoggle.h"

/**
 * Reads a port's panel option. Classic Co-op also keeps the chosen CPU ally's settings.
 * @param option Panel option id.
 * @param player Fighter's port.
 * @return Saved value for an eligible port, or zero for a game-assigned CPU in 1P.
 */
s32 gmRemixPanelGet(s32 option, s32 player)
{
    if (gmRemixToggleModeIsGuarded() && (gSCManagerBattleState->players[player].pkind != nFTPlayerKindMan))
    {
        const SCPlayerData *slot = &gSCManagerBattleState->players[player];
        s32 coop_player = sc1PManagerIsCoopActive() ? gSCManagerSceneData.coop_player2 : -1;

        if ((slot->pkind != nFTPlayerKindCom) || !gmRemixPanelIsSelectedCpuAlly(player, coop_player, slot->is_spgame_enemy))
        {
            return 0;
        }
    }
    return remix_panel_get(option, player);
}

#endif
