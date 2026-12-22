#ifndef _MNPLAYERSCOOPRULES_H_
#define _MNPLAYERSCOOPRULES_H_

#ifdef PORT

/*
 * Pure rules of the Classic Co-op character select (docs/classic_coop.md), kept apart so the headless unit tests (tests/remix)
 * run them.
 */

/** Pixels the option block of the 1P character select moves right, so it clears the second player's panel. */
#define MNPLAYERSCOOP_OPTIONS_SHIFT_X 22

/** Top of the hit zone of the arrows of each option row (mnPlayers1PGameCheckLevelArrowRInRange, ...CheckStockArrowRInRange). */
#define MNPLAYERSCOOP_LEVEL_HIT_Y 155
#define MNPLAYERSCOOP_STOCK_HIT_Y 175

/**
 * Whether a character select slot takes no player: slots 3 and 4 of a screen for two players.
 *
 * @param is_two_player_screen Non-zero in Classic Co-op and in the 12-Character Battle.
 * @param player Slot, 0 to 3.
 * @return 1 when the slot is closed, else 0.
 */
extern int mnPlayersCoopRulesIsSlotClosed(int is_two_player_screen, int player);

/**
 * Arrow of an option row under the cursor.
 *
 * @param cursor_x X of the cursor sprite.
 * @param cursor_y Y of the cursor sprite.
 * @param hit_y MNPLAYERSCOOP_LEVEL_HIT_Y or MNPLAYERSCOOP_STOCK_HIT_Y.
 * @return -1 for the left arrow, 1 for the right one, 0 for none.
 */
extern int mnPlayersCoopRulesGetArrowStep(float cursor_x, float cursor_y, int hit_y);

/**
 * Option value after an arrow press; it stops at both ends, like the options of the 1P character select.
 *
 * @param value Current 0-based value.
 * @param step -1 or 1.
 * @param max Highest value.
 * @return The new value, equal to `value` at an end.
 */
extern int mnPlayersCoopRulesStepValue(int value, int step, int max);

#endif

#endif
