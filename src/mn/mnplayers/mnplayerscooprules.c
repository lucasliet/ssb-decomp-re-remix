#ifdef PORT

#include "mn/mnplayers/mnplayerscooprules.h"

#define MNPLAYERSCOOP_OPEN_SLOTS 2

/* Hit zones of the 1P character select, before the shift */
#define MNPLAYERSCOOP_ARROW_L_X 190
#define MNPLAYERSCOOP_ARROW_R_X 258
#define MNPLAYERSCOOP_ARROW_WIDTH 22
#define MNPLAYERSCOOP_ARROW_HEIGHT 19

/* Fingertip of the cursor sprite */
#define MNPLAYERSCOOP_CURSOR_TIP_X 20.0F
#define MNPLAYERSCOOP_CURSOR_TIP_Y 3.0F

int mnPlayersCoopRulesIsSlotClosed(int is_two_player_screen, int player)
{
    return ((is_two_player_screen != 0) && (player >= MNPLAYERSCOOP_OPEN_SLOTS)) ? 1 : 0;
}

static int mnPlayersCoopRulesIsInArrow(float tip_x, int arrow_x)
{
    int left_x = arrow_x + MNPLAYERSCOOP_OPTIONS_SHIFT_X;

    return (tip_x >= left_x) && (tip_x <= (left_x + MNPLAYERSCOOP_ARROW_WIDTH));
}

int mnPlayersCoopRulesGetArrowStep(float cursor_x, float cursor_y, int hit_y)
{
    float tip_x = cursor_x + MNPLAYERSCOOP_CURSOR_TIP_X;
    float tip_y = cursor_y + MNPLAYERSCOOP_CURSOR_TIP_Y;

    if ((tip_y < hit_y) || (tip_y > (hit_y + MNPLAYERSCOOP_ARROW_HEIGHT)))
    {
        return 0;
    }
    if (mnPlayersCoopRulesIsInArrow(tip_x, MNPLAYERSCOOP_ARROW_R_X))
    {
        return 1;
    }
    return mnPlayersCoopRulesIsInArrow(tip_x, MNPLAYERSCOOP_ARROW_L_X) ? -1 : 0;
}

int mnPlayersCoopRulesStepValue(int value, int step, int max)
{
    int next = value + step;

    return ((next < 0) || (next > max)) ? value : next;
}

#endif
