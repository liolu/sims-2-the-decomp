/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CActorSprite_SetAnimation();
s32 CActorSprite_SetResource();
void CActorSprite_ReleasePalette(void *, s32);
void CActorSprite_SetPaletteSlot(void *, s32);
extern u16 data_ov010_021529cc;
extern u32 data_ov010_02152b0c[];

typedef struct {
    s32 x, y;
} Vec;

/* Moves the current player fruit marker when the turn changes: new image and height 0x84 + 13 x player, in front
 * of their score. */
void CMooGooMonkey_UpdateTurnMarker(CMooGooMonkey *self) {
    s32 x0[2];
    s32 x1[2];
    u8 *game;
    s32 imageId;
    u8 curPlayer;
    u8 oldPlayer;
    game      = self->game;
    curPlayer = *(u8 *) (game + 0x1E6);
    oldPlayer = self->actorPlayer;
    if (oldPlayer == curPlayer) {
        return;
    }
    self->actorPlayer = curPlayer;
    CActorSprite_ReleasePalette(self, oldPlayer);
    if (self->actorPlayer == 0) {
        CActorSprite_SetPaletteSlot(self, 8);
    } else {
        CActorSprite_SetPaletteSlot(self, 7);
    }
    ((Vec *) x0)->y = ((curPlayer * 0xD) + 0x84) << 0xC;
    ((Vec *) x1)->y = ((Vec *) x0)->y;
    ((Vec *) x0)->x = 0xF000;
    ((Vec *) x1)->x = 0xF000;
    self->actorX    = ((Vec *) x1)->x;
    self->actorY    = ((Vec *) x1)->y;
    imageId         = data_ov010_02152b0c[curPlayer];
    CActorSprite_SetResource(self, imageId);
    CActorSprite_SetAnimation(self, imageId, data_ov010_021529cc, 0);
}
