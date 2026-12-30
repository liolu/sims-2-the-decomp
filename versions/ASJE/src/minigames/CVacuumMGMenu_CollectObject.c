/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 data_ov017_0214c368;
extern u8 *gState;

typedef struct {
    u16 v;
} Fh;
typedef struct {
    u16 a;
    u16 b;
} H2;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} B4;

void Bg_SetControl(s32, Fh);
void Bg_ClearLayerWithTile(s32, s32);
s32 Bg_LoadFileWithControl(Fh, s32, s32, s32, s32, s32, s32, H2, B4, s32);
void Bg_DrawTileFrame(s32, s32, s32, s32, s32, s32, s32);
void Bg_SetScrollX(s32, s32);
void Bg_SetScrollY(s32, s32);
void *Text_GetString(s32);
void CActorSprite_SetText(s32, void *);
void CActorSprite_CenterTextAt(u8 *, s32, s32);
s32 Pocket_FindItem(u8 *, u32);
void State_SetFlag(s32, s32, s32);
void Pocket_AddItem(s32, s32);
s32 Sound_Play(s32);
void CVacuumMGMenu_AddDust(u8 *);

/* Collects the sucked object: shows its name for 60 frames, then depending on +0x168 adds its price (1), dirties
 * the screen (2) or gives pocket item 0x52 (3). */
void CVacuumMGMenu_CollectObject(CVacuumMGMenu *self) {
    Fh fh;
    GameState *state;
    u8 *pb;
    u16 *ph;

    if ((s8) self->nameTimer == 0) {
        fh.v = *(u16 *) &data_ov017_0214c368;
        Bg_SetControl(1, fh);
        Bg_ClearLayerWithTile(1, 0);
        {
            H2 h;
            B4 b    = {0, 0, 0, 0};
            u16 *hp = (u16 *) &h;
            hp[0]   = 0;
            hp[1]   = 0;

            Bg_LoadFileWithControl(fh, 0x2191, 0xB7, 0, 0x20, 0, 0x10, h, b, 3);
            Bg_DrawTileFrame(1, 0xB7, 2, 0, 0, 0x10, 4);
            Bg_SetScrollX(1, -0x400000);
            Bg_SetScrollY(1, -0xA00000);
        }
    }
    self->nameTimer = 0x3C;
    CActorSprite_SetText((s32) self->nameSprite, Text_GetString(*(u16 *) ((u8 *) self + 0x100 + 0x86)));
    CActorSprite_CenterTextAt(self->nameSprite, 0x80, 0xA8);
    *(s32 *) (self->nameSprite + 4) |= 1;
    switch (self->rewardType) {
        case 3:
            ((u8 *) state) = gState;
            if (*(s32 *) ((u8 *) state + 0x2000 + 0x15C) >= 6) {
                return;
            }
            if (Pocket_FindItem(state->player, 0x52) != 6) {
                return;
            }
            State_SetFlag((s32) gState, 0x20, 0);
            Pocket_AddItem((s32) gState + 0x18, 0x52);
            return;
        case 1:
            if (*(u16 *) ((u8 *) self + 0x100 + 0x60) == 0) {
                return;
            }
            Sound_Play(0x172);
            self->earnings += *(u16 *) ((u8 *) self + 0x100 + 0x60);
            return;
        case 2:
            CVacuumMGMenu_AddDust(((u8 *) self));
            return;
    }
}
