/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a;
    u16 b;
} A16;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} B8;
typedef struct {
    void *p;
    u8 pad[0x10];
} Ent;

void CActorSprite_SetPriority(void *, s32);
void Bg_ClearLayer(s32);
M2C_UNK Bg_SetScrollY(s32, s32);
M2C_UNK Bg_SetScrollX(s32, s32);
M2C_UNK Bg_DrawTileFrame(s32, s32, s32, s32, s32, s32, s32);
M2C_UNK Bg_ClearLayerWithTile(s32, s32);
M2C_UNK Bg_SetControl(s32, S16);
M2C_UNK Bg_LoadFileWithControl(S16, s32, s32, s32, s32, s32, s32, A16, B8, s32);
M2C_UNK Text_DrawWrapped(s32, s32, s32, s32, s32, s32);
M2C_UNK Text_SetLineHeight(s32);
M2C_UNK Text_SetFont(s32, s32, s32);
M2C_UNK Text_SetLayer(S16);
s32 Text_GetString(s32);
extern S16 data_0211754c;

/* Opens the message window on layer 3 with text textId and blocks the game (+0x306, +0x2F7); does nothing if the
 * game is over (+0x307). */
void CPirateCards_ShowMessage(CPirateCards *self, s32 textId) {
    S16 sv;
    A16 av;
    B8 bv;
    u8 *pb;
    u16 *pa;
    u8 i;

    if ((self->opponentMode == 0 && self->curPlayer == 0) || self->opponentMode != 0) {
        for (i = 0; i < 10; i++) {
            Ent *e = (Ent *) ((u8 *) self + i * 0x14);
            if (*(void **) ((u8 *) e + 0xc4) != 0) {
                CActorSprite_SetPriority(*(void **) ((u8 *) e + 0xc4), 1);
            }
            if (*(void **) ((u8 *) e + 0x18c) != 0) {
                CActorSprite_SetPriority(*(void **) ((u8 *) e + 0x18c), 1);
            }
        }
    }
    if ((s8) self->messageOpen != 0 && self->gameOver == 0) {
        self->messageOpen = 0;
        Bg_ClearLayer(3);
        self->messageShown = 0;
        self->messageOnTop = 0;
    }
    if (self->gameOver != 0) {
        return;
    }
    sv = data_0211754c;
    Bg_SetControl(3, sv);
    Bg_ClearLayerWithTile(3, 0);
    pb    = (u8 *) &bv;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    pa    = (u16 *) &av;
    pa[0] = 0;
    pa[1] = 0;
    Bg_LoadFileWithControl(sv, 0x19d1, 1, 0, 0, 0, 0x10, av, bv, 3);
    Bg_DrawTileFrame(3, 1, 0xd, 0, 0, 0x12, 0x12);
    Text_SetFont(3, 0, -1);
    Text_SetLayer(sv);
    Text_SetLineHeight(0xC);
    Text_DrawWrapped(0xA, 8, 8, 0x80, Text_GetString(textId), 0);
    Bg_SetScrollX(3, -0x380000);
    Bg_SetScrollY(3, -0x200000);
    self->messageShown      = 1;
    self->messageOpen       = 1;
    self->messageJustOpened = 1;
    self->messageOnTop      = 1;
}
