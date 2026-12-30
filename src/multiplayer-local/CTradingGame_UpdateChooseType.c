/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gState;
extern u8 *gGame;
extern u8 *gStylus;
extern u8 data_02127a40[];

void Game_OpenMenu(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void Sound_Play(s32 a);

static inline s32 hit(u16 x, u16 y, u8 *r) {
    u16 rh = *(u16 *) (r + 6);
    u16 rw = *(u16 *) (r + 4);
    u16 ry = *(u16 *) (r + 2);
    u16 rx = *(u16 *) (r + 0);
    if (x >= rx && x < rx + rw && y >= ry && y < ry + rh) {
        return 1;
    }
    return 0;
}

/* Step 0: choice between giving a song (command 8, step 1) or a painting (command 7, step 2) to the other player. */
void CTradingGame_UpdateChooseType(CTradingGame *self) {
    s32 command;
    StylusState *stylus;
    u16 y;
    u16 x;

    command = *(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x228);
    if (command == 8) {
        Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
        Game_OpenMenu(gGame, 0x30, 1, 1, 0, 0);
        return;
    }
    if (command == 7) {
        Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
        Game_OpenMenu(gGame, 0x30, 1, 2, 0, 0);
        return;
    }
    ((u8 *) stylus) = gStylus;
    if ((((u32) (stylus->touching << 27)) >> 31) == 0) {
        return;
    }
    x = stylus->x;
    y = stylus->y;
    if (hit(x, y, data_02127a40)) {
        *(s32 *) (self->unk_44 + 4) &= ~1;
        *(s32 *) (self->unk_48 + 4) |= 1;
        Sound_Play(0x159);
        *(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x428) = 8;
        return;
    }
    if (hit(x, y, data_02127a40 + 8)) {
        *(s32 *) (self->unk_50 + 4) &= ~1;
        *(s32 *) (self->unk_54 + 4) |= 1;
        Sound_Play(0x159);
        *(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x428) = 7;
    }
}
