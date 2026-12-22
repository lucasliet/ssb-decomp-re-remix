#ifdef PORT

#include <ft/fighter.h>
#include <mn/menu.h>
#include <sc/scene.h>
#include <reloc_data.h>
#include <sys/audio.h>
#include "mn/mnplayers/mnplayerscoop.h"
#include "mn/mnplayers/mnplayerscooprules.h"

extern void *func_800269C0_275C0(u16 id);

#define MNPLAYERSCOOP_GOBJ_LINK 25
#define MNPLAYERSCOOP_DL_LINK 26
#define MNPLAYERSCOOP_BLINK_WAIT 10

#define MNPLAYERSCOOP_ARROW_L_X (194.0F + MNPLAYERSCOOP_OPTIONS_SHIFT_X)
#define MNPLAYERSCOOP_ARROW_R_X (269.0F + MNPLAYERSCOOP_OPTIONS_SHIFT_X)
#define MNPLAYERSCOOP_STOCKS_X (207.0F + MNPLAYERSCOOP_OPTIONS_SHIFT_X)
#define MNPLAYERSCOOP_STOCK_WIDTH 12

/* The outline goes further right than the rest: its round end would touch the second panel */
#define MNPLAYERSCOOP_OUTLINE_X 160.0F

typedef struct MNPlayersCoopOption
{
    f32 arrow_y;
    s32 hit_y;
    s32 max;

} MNPlayersCoopOption;

static const MNPlayersCoopOption dMNPlayersCoopOptions[MNPLAYERSCOOP_OPTIONS_NUM] =
{
    { 158.0F, MNPLAYERSCOOP_LEVEL_HIT_Y, nSC1PGameDifficultyVeryHard },
    { 178.0F, MNPLAYERSCOOP_STOCK_HIT_Y, 4 }
};

static u32 dMNPlayersCoopFileIDs[] = { llMNPlayers1PModeFileID, llFTStocksZakoFileID };

static void *sMNPlayersCoopFiles[ARRAY_COUNT(dMNPlayersCoopFileIDs)];
static void *sMNPlayersCoopCommonFile;
static void *sMNPlayersCoopDifficultyFile;
static GObj *sMNPlayersCoopValueGObjs[MNPLAYERSCOOP_OPTIONS_NUM];
static s32 sMNPlayersCoopValues[MNPLAYERSCOOP_OPTIONS_NUM];

void mnPlayersCoopSetup(void *common_file, void *difficulty_file)
{
    s32 option;

    lbRelocLoadFilesListed(dMNPlayersCoopFileIDs, sMNPlayersCoopFiles);

    sMNPlayersCoopCommonFile = common_file;
    sMNPlayersCoopDifficultyFile = difficulty_file;

    for (option = 0; option < MNPLAYERSCOOP_OPTIONS_NUM; option++)
    {
        sMNPlayersCoopValueGObjs[option] = NULL;
        sMNPlayersCoopValues[option] = 0;
    }
}

/** Adds a sprite to a GObj of the block at a screen position. */
static SObj *mnPlayersCoopAddSprite(GObj *gobj, Sprite *sprite, f32 x, f32 y)
{
    SObj *sobj = lbCommonMakeSObjForGObj(gobj, sprite);

    sobj->sprite.attr &= ~SP_FASTCOPY;
    sobj->sprite.attr |= SP_TRANSPARENT;
    sobj->pos.x = x;
    sobj->pos.y = y;

    return sobj;
}

static void mnPlayersCoopSetColor(SObj *sobj, u8 red, u8 green, u8 blue)
{
    sobj->sprite.red = red;
    sobj->sprite.green = green;
    sobj->sprite.blue = blue;
}

static SObj *mnPlayersCoopGetArrow(GObj *gobj, s32 direction)
{
    SObj *sobj;

    for (sobj = SObjGetStruct(gobj); sobj != NULL; sobj = sobj->next)
    {
        if (sobj->user_data.s == direction)
        {
            return sobj;
        }
    }
    return NULL;
}

/** Adds or removes one arrow, so an option at its end shows only the arrow that still works. */
static void mnPlayersCoopUpdateArrow(GObj *gobj, s32 direction, sb32 is_shown, f32 y)
{
    SObj *sobj = mnPlayersCoopGetArrow(gobj, direction);

    if (is_shown == FALSE)
    {
        if (sobj != NULL)
        {
            gcEjectSObj(sobj);
        }
        return;
    }
    if (sobj != NULL)
    {
        return;
    }
    if (direction < 0)
    {
        sobj = mnPlayersCoopAddSprite(gobj, lbRelocGetFileData(Sprite*, sMNPlayersCoopCommonFile, llMNPlayersCommonArrowLSprite), MNPLAYERSCOOP_ARROW_L_X, y);
    }
    else sobj = mnPlayersCoopAddSprite(gobj, lbRelocGetFileData(Sprite*, sMNPlayersCoopCommonFile, llMNPlayersCommonArrowRSprite), MNPLAYERSCOOP_ARROW_R_X, y);

    sobj->user_data.s = direction;
}

/** Blinks the arrows of an option (mnPlayers1PGameLevelThreadUpdate, mnPlayers1PGameStockThreadUpdate). */
static void mnPlayersCoopArrowsThreadUpdate(GObj *gobj)
{
    s32 option_id = gobj->user_data.s;
    const MNPlayersCoopOption *option = &dMNPlayersCoopOptions[option_id];
    s32 blink_wait = MNPLAYERSCOOP_BLINK_WAIT;

    while (TRUE)
    {
        blink_wait--;

        if (blink_wait == 0)
        {
            blink_wait = MNPLAYERSCOOP_BLINK_WAIT;
            gobj->flags = (gobj->flags == GOBJ_FLAG_HIDDEN) ? GOBJ_FLAG_NONE : GOBJ_FLAG_HIDDEN;
        }
        mnPlayersCoopUpdateArrow(gobj, -1, (sMNPlayersCoopValues[option_id] > 0) ? TRUE : FALSE, option->arrow_y);
        mnPlayersCoopUpdateArrow(gobj, 1, (sMNPlayersCoopValues[option_id] < option->max) ? TRUE : FALSE, option->arrow_y);
        gcSleepCurrentGObjThread(1);
    }
}

static GObj *mnPlayersCoopMakeGObj(void (*proc_display)(GObj*))
{
    GObj *gobj = gcMakeGObjSPAfter(0, NULL, MNPLAYERSCOOP_GOBJ_LINK, GOBJ_PRIORITY_DEFAULT);

    gcAddGObjDisplay(gobj, proc_display, MNPLAYERSCOOP_DL_LINK, GOBJ_PRIORITY_DEFAULT, ~0);

    return gobj;
}

/** Draws the bar behind the "Option" title, then the sprites of the block (mnPlayers1PGameLabelsProcDisplay). */
static void mnPlayersCoopLabelsProcDisplay(GObj *gobj)
{
    gDPPipeSync(gSYTaskmanDLHeads[0]++);
    gDPSetCycleType(gSYTaskmanDLHeads[0]++, G_CYC_1CYCLE);
    gDPSetCombineLERP(gSYTaskmanDLHeads[0]++, 0, 0, 0, PRIMITIVE,  0, 0, 0, PRIMITIVE,  0, 0, 0, PRIMITIVE,  0, 0, 0, PRIMITIVE);
    gDPSetRenderMode(gSYTaskmanDLHeads[0]++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetPrimColor(gSYTaskmanDLHeads[0]++, 0, 0, 0x57, 0x60, 0x88, 0xFF);
    gDPFillRectangle(gSYTaskmanDLHeads[0]++, 157 + MNPLAYERSCOOP_OPTIONS_SHIFT_X, 136, 320, 141);
    gDPPipeSync(gSYTaskmanDLHeads[0]++);
    gDPSetRenderMode(gSYTaskmanDLHeads[0]++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
    gDPSetCycleType(gSYTaskmanDLHeads[0]++, G_CYC_1CYCLE);

    lbCommonClearExternSpriteParams();
    lbCommonDrawSObjAttr(gobj);
}

static void mnPlayersCoopMakeOutline(GObj *gobj)
{
    SObj *sobj = mnPlayersCoopAddSprite(gobj, lbRelocGetFileData(Sprite*, sMNPlayersCoopFiles[0], llMNPlayers1PModeOptionOutlineSprite), MNPLAYERSCOOP_OUTLINE_X, 141.0F);

    mnPlayersCoopSetColor(sobj, 0x57, 0x60, 0x88);
    sobj->cms = G_TX_WRAP;
    sobj->cmt = G_TX_MIRROR;
    sobj->masks = 0;
    sobj->maskt = 5;
    sobj->lrs = 184;
    sobj->lrt = 64;
}

void mnPlayersCoopMakeLabels(void)
{
    GObj *gobj = mnPlayersCoopMakeGObj(mnPlayersCoopLabelsProcDisplay);
    SObj *sobj;
    s32 option;

    sobj = mnPlayersCoopAddSprite(gobj, lbRelocGetFileData(Sprite*, sMNPlayersCoopFiles[0], llMNPlayers1PMode1PlayerGameTextSprite), 27.0F, 24.0F);
    mnPlayersCoopSetColor(sobj, 0xE3, 0xAC, 0x04);

    sobj = mnPlayersCoopAddSprite(gobj, lbRelocGetFileData(Sprite*, sMNPlayersCoopFiles[0], llMNPlayers1PModeOptionTextSprite), 180.0F + MNPLAYERSCOOP_OPTIONS_SHIFT_X, 129.0F);
    mnPlayersCoopSetColor(sobj, 0xAF, 0xB1, 0xCC);
    sobj->envcolor.r = 0x00;
    sobj->envcolor.g = 0x00;
    sobj->envcolor.b = 0x00;

    mnPlayersCoopMakeOutline(gobj);

    sobj = mnPlayersCoopAddSprite(gobj, lbRelocGetFileData(Sprite*, sMNPlayersCoopFiles[0], llMNPlayers1PModeLevelColonTextSprite), 145.0F + MNPLAYERSCOOP_OPTIONS_SHIFT_X, 159.0F);
    mnPlayersCoopSetColor(sobj, 0xC5, 0xB6, 0xA7);

    sobj = mnPlayersCoopAddSprite(gobj, lbRelocGetFileData(Sprite*, sMNPlayersCoopFiles[0], llMNPlayers1PModeStockColonTextSprite), 144.0F + MNPLAYERSCOOP_OPTIONS_SHIFT_X, 179.0F);
    mnPlayersCoopSetColor(sobj, 0xC5, 0xB6, 0xA7);

    for (option = 0; option < MNPLAYERSCOOP_OPTIONS_NUM; option++)
    {
        gobj = mnPlayersCoopMakeGObj(lbCommonDrawSObjAttr);
        gobj->user_data.s = option;
        gcAddGObjProcess(gobj, mnPlayersCoopArrowsThreadUpdate, nGCProcessKindThread, 1);
    }
}

/** Adds the name of a difficulty (mnPlayers1PGameMakeLevel). */
static void mnPlayersCoopAddLevel(GObj *gobj, s32 level)
{
    const intptr_t offsets[] =
    {
        llMNPlayersDifficultyVeryEasyTextSprite,
        llMNPlayersDifficultyEasyTextSprite,
        llMNPlayersDifficultyNormalTextSprite,
        llMNPlayersDifficultyHardTextSprite,
        llMNPlayersDifficultyVeryHardTextSprite
    };
    const f32 pos_x[] = { 204.0F, 219.0F, 209.0F, 219.0F, 205.0F };
    const SYColorRGB colors[] =
    {
        { 0x41, 0x6F, 0xE4 },
        { 0x8D, 0xBB, 0x5A },
        { 0xE4, 0xBE, 0x41 },
        { 0xE4, 0x78, 0x41 },
        { 0xE4, 0x41, 0x41 }
    };
    SObj *sobj = mnPlayersCoopAddSprite(gobj, lbRelocGetFileData(Sprite*, sMNPlayersCoopDifficultyFile, offsets[level]), pos_x[level] + MNPLAYERSCOOP_OPTIONS_SHIFT_X, 159.0F);

    mnPlayersCoopSetColor(sobj, colors[level].r, colors[level].g, colors[level].b);
}

/** Adds one neutral stock icon per stock: the count is the same for both players (mnPlayers1PGameMakeStock without a fighter). */
static void mnPlayersCoopAddStocks(GObj *gobj, s32 stock)
{
    s32 i;

    for (i = stock; i >= 0; i--)
    {
        mnPlayersCoopAddSprite(gobj, lbRelocGetFileData(Sprite*, sMNPlayersCoopFiles[1], llFTStocksZakoSprite), (i * MNPLAYERSCOOP_STOCK_WIDTH) + MNPLAYERSCOOP_STOCKS_X, 179.0F);
    }
}

void mnPlayersCoopMakeValue(s32 option, s32 value)
{
    if (sMNPlayersCoopValueGObjs[option] != NULL)
    {
        gcEjectGObj(sMNPlayersCoopValueGObjs[option]);
    }
    sMNPlayersCoopValueGObjs[option] = mnPlayersCoopMakeGObj(lbCommonDrawSObjAttr);
    sMNPlayersCoopValues[option] = value;

    if (option == MNPLAYERSCOOP_OPTION_LEVEL)
    {
        mnPlayersCoopAddLevel(sMNPlayersCoopValueGObjs[option], value);
    }
    else mnPlayersCoopAddStocks(sMNPlayersCoopValueGObjs[option], value);
}

sb32 mnPlayersCoopCheckArrowPress(f32 cursor_x, f32 cursor_y, s32 option, s32 *value)
{
    s32 step = mnPlayersCoopRulesGetArrowStep(cursor_x, cursor_y, dMNPlayersCoopOptions[option].hit_y);
    s32 next;

    if (step == 0)
    {
        return FALSE;
    }
    next = mnPlayersCoopRulesStepValue(*value, step, dMNPlayersCoopOptions[option].max);

    if (next != *value)
    {
        *value = next;
        func_800269C0_275C0(nSYAudioFGMMenuScroll2);
        mnPlayersCoopMakeValue(option, next);
    }
    return TRUE;
}

#endif
