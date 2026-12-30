/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern s32 CActorSprite_GetAnchorPoint(u8 *, u32, void *);

/* Moves card mover mover by 4 pixels per frame towards its target x (+0x88); if carryCard is nonzero, the played
 * card follows it. */
void CMooGooMonkey_MoveCardMover(CMooGooMonkey *self, CMooGooActor *mover, s32 carryCard) {
    volatile s32 tmp[25];
    u8 *playerRec;
    CMooGooActor *handCard;
    u8 *base;
    s32 v88;
    s32 r3;
    s32 ip;
    enum {
        L2000 = 0x2000
    } lr;
    s32 v;
    s32 slotIndex;
    s32 r0;
    s32 r1;
    s32 sh;

    v       = self->currentPlayer;
    v88     = mover->rot.y;
    tmp[24] = v88;
    tmp[7]  = v88;
    r3      = mover->posX;
    if (r3 < v88) {
        tmp[1]      = 0x4000;
        tmp[8]      = 0x4000;
        mover->posX = mover->posX + 0x4000;
    } else {
        tmp[9] = v88;
        if (r3 > v88) {
            tmp[2]      = 0x4000;
            tmp[10]     = 0x4000;
            mover->posX = mover->posX - 0x4000;
        }
    }
    lr      = L2000;
    tmp[4]  = lr;
    tmp[18] = lr;
    ip      = mover->rot.y;
    r3      = ip + 0x2000;
    tmp[3]  = r3;
    tmp[11] = r3;
    v88     = mover->posX;
    if (v88 <= r3) {
        r3      = ip - lr;
        tmp[6]  = lr;
        tmp[19] = lr;
        tmp[5]  = r3;
        tmp[12] = r3;
        if (v88 >= r3) {
            r3          = mover->rot.y;
            tmp[13]     = r3;
            mover->posX = r3;
        }
    }
    if (carryCard == 0) {
        return;
    }
    playerRec         = (u8 *) self + v * 0x28;
    slotIndex         = ((u32) (playerRec[0x159] << 24)) >> 28;
    ((u8 *) handCard) = *(u8 **) (playerRec + (slotIndex << 2) + 0x13C);
    CActorSprite_GetAnchorPoint(*(u8 **) (((u8 *) self) + 0x1B4), 0, &tmp[0]);
    v                      = *(s8 *) &tmp[0];
    sh                     = v << 12;
    tmp[15]                = sh;
    tmp[22]                = sh;
    r0                     = self->cardMover->posX + (v << 12);
    tmp[14]                = r0;
    tmp[20]                = r0;
    handCard->posX         = r0;
    tmp[17]                = sh;
    tmp[23]                = sh;
    r1                     = self->cardMover->posX + (v << 12);
    tmp[16]                = r1;
    tmp[21]                = r1;
    base                   = handCard->unk_74;
    *(s32 *) (base + 0x50) = r1;
}
