#ifndef _MNPLAYERSCOOP_H_
#define _MNPLAYERSCOOP_H_

#ifdef PORT

#include <ssb_types.h>

/*
 * 1P Game Co-op character select (docs/1p_game_coop.md): the title and the Option block (Level and Stock) of the 1P character
 * select, next to the panels of the two players. The slots, cursors and fighters are the ones of mnplayersvs.c.
 */

/** Options of the block. */
#define MNPLAYERSCOOP_OPTION_LEVEL 0
#define MNPLAYERSCOOP_OPTION_STOCK 1
#define MNPLAYERSCOOP_OPTIONS_NUM 2

/**
 * Loads the files of the block and forgets the objects of an earlier visit. Call it once per scene, after the file loader starts.
 *
 * @param common_file Loaded llMNPlayersCommonFileID (arrows).
 * @param difficulty_file Loaded llMNPlayersDifficultyFileID (level names).
 */
extern void mnPlayersCoopSetup(void *common_file, void *difficulty_file);

/** Draws the title, the frame of the block, its labels and its blinking arrows. */
extern void mnPlayersCoopMakeLabels(void);

/**
 * Draws the value of an option again.
 *
 * @param option MNPLAYERSCOOP_OPTION_*.
 * @param value 0-based value: nSC1PGameDifficulty* or the stock count minus one.
 */
extern void mnPlayersCoopMakeValue(s32 option, s32 value);

/**
 * Presses the arrow under a cursor: changes the value, draws it and plays the scroll sound.
 *
 * @param cursor_x X of the cursor sprite.
 * @param cursor_y Y of the cursor sprite.
 * @param option MNPLAYERSCOOP_OPTION_*.
 * @param value Value of the option, changed in place.
 * @return TRUE when the cursor is on an arrow of the option.
 */
extern sb32 mnPlayersCoopCheckArrowPress(f32 cursor_x, f32 cursor_y, s32 option, s32 *value);

#endif

#endif
