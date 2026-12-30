/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u32 gState;
extern u32 gFxZero;

M2C_UNK Mem_New();
M2C_UNK CActorHero_Ctor();
M2C_UNK CActorHero_ApplyLook();
M2C_UNK CActorHero_RefreshLook();
M2C_UNK CActor_GetBasicAnim();
M2C_UNK Actor_PlayAnim();

/* Creates the player actor with model State+0x47D0 and look State+0x47AC, puts it at its start position and
 * returns it. */
u8 *World_CreatePlayer(void) {
    volatile s32 scratch[8];
    u32 posX;
    CActorHero *hero;
    u32 modelId;
    u32 coord;
    s32 moved;
    enum {
        K4 = 0x4000
    } k4;
    enum {
        K5 = -0x14000
    } k5;

    modelId       = ((GameState *) gState)->playerModel;
    ((u8 *) hero) = (u8 *) Mem_New(0x244, 3, 4, (u8 *) gState + 0x4700);
    if (hero != 0) {
        ((u8 *) hero) = (u8 *) CActorHero_Ctor(((u8 *) hero), modelId);
    }
    if (*(u32 *) gState & 1) {
        CActorHero_ApplyLook(hero, ((GameState *) gState)->playerLook);
    } else {
        CActorHero_RefreshLook(hero);
    }
    Actor_PlayAnim(hero, CActor_GetBasicAnim(hero, 1), 1, 1, 0);
    hero->flags = (u32) hero->flags | 4;
    posX        = gFxZero;
    scratch[5]  = posX;
    k4          = K4;
    k5          = K5;
    scratch[6]  = k4;
    scratch[7]  = k5;
    if (posX != (coord = (u32) hero->pos.x, scratch[0] = coord, coord) ||
        k4 != (coord = (u32) hero->pos.y, scratch[1] = coord, coord) ||
        k5 != (coord = (u32) hero->pos.z, scratch[2] = coord, coord)) {
        moved = 1;
    } else {
        moved = 0;
    }
    if (moved != 0) {
        hero->pos.x       = scratch[5];
        coord             = scratch[6];
        scratch[3]        = coord;
        hero->pos.y       = coord;
        coord             = scratch[7];
        scratch[4]        = coord;
        hero->pos.z       = coord;
        hero->matrixDirty = 1;
    }
    return ((u8 *) hero);
}
