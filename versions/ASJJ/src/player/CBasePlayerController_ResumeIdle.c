/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

u16 CActor_GetBasicAnim(void *, M2C_UNK);
M2C_UNK Actor_PlayAnim(void *, u16, M2C_UNK, M2C_UNK, s32);
s32 Random_GetUpTo(M2C_UNK);

typedef enum {
    KK = 0x32000
} KE;

/* Message 4: puts the player back into the idle animation (or pose +0x7C if +0x30 is set), and shows the hidden
 * actor +0x80 again at height 50. */
s32 CBasePlayerController_ResumeIdle(CBasePlayerController *self) {
    volatile s32 scratch[11];
    u8 *hiddenPtr;
    u8 *p;
    s32 animVariant;
    s32 moved;
    s32 x, y, z, coord;
    KE height;

    if (*((u8 *) self + 0x30) != 0) {
        *((u8 *) self + 0x30) = 0;
        Actor_PlayAnim(self->actor, (u16) self->unk_7C, 1, 1, 0);
    } else {
        animVariant = 1;
        if (self->actor->anim != 0) {
            *((u8 *) &self->idleCountdown) = *((u8 *) &self->idleCountdown) - 1;
            if (*((u8 *) &self->idleCountdown) == 0) {
                *((u8 *) &self->idleCountdown) = Random_GetUpTo(6) + 6;
                animVariant                    = 2;
            }
        }
        Actor_PlayAnim(self->actor, CActor_GetBasicAnim(self->actor, animVariant), 1, 1, 0);
        hiddenPtr = self->hiddenActor;
        if (hiddenPtr != NULL) {
            height                   = KK;
            *(s32 *) (hiddenPtr + 4) = *(s32 *) (hiddenPtr + 4) & ~1;
            scratch[0]               = height;
            p                        = self->hiddenActor;
            scratch[1]               = height;
            x                        = *(s32 *) (p + 0x78);
            scratch[8]               = x;
            scratch[9]               = height;
            z                        = *(s32 *) (p + 0x80);
            scratch[10]              = z;
            coord                    = *(volatile s32 *) (p + 0x78);
            scratch[2]               = coord;
            if (x != coord || (y = *(volatile s32 *) (p + 0x7C), scratch[3] = y, height != y) ||
                (y = *(volatile s32 *) (p + 0x80), scratch[4] = y, z != y)) {
                moved = 1;
            } else {
                moved = 0;
            }
            if (moved != 0) {
                coord               = scratch[8];
                scratch[5]          = coord;
                *(s32 *) (p + 0x78) = coord;
                coord               = scratch[9];
                scratch[6]          = coord;
                *(s32 *) (p + 0x7C) = coord;
                coord               = scratch[10];
                scratch[7]          = coord;
                *(s32 *) (p + 0x80) = coord;
                *(u8 *) (p + 0xDC)  = 1;
            }
            self->hiddenActor = NULL;
        }
    }
    return 0;
}
