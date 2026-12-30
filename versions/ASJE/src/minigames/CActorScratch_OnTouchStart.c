/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CActorScratch_EraseStroke(void *a, void *b, s32 c, s32 d);

/* Starts scratching: refused if another panel is in progress (menu +0xDC and +0xDE) or this one is finished;
 * otherwise enters state 1 and scratches. */
void CActorScratch_OnTouchStart(void *self) {
    u8 *bytes = (u8 *) self;
    volatile s32 tmp[3];
    s32 posX;
    s32 posY;
    s32 tmpY;
    u16 panelId;
    u8 *p;

    p = ((CActorScratch *) bytes)->menu;
    if (p[0xDC] != 0) {
        if (((CActorScratch *) bytes)->id != *(u16 *) (p + 0xDE)) {
            return;
        }
    }
    if (p[0xDD] == 0) {
        return;
    }
    if ((u32) * (s32 *) &((CActorScratch *) bytes)->scratchState > 1) {
        return;
    }
    posX                                    = ((CActorScratch *) bytes)->pos.z;
    posY                                    = ((CActorScratch *) bytes)->rot.x;
    tmp[0]                                  = posX;
    tmp[1]                                  = posY;
    ((CActorScratch *) bytes)->scale.x      = posX;
    tmpY                                    = tmp[1];
    tmp[2]                                  = tmpY;
    ((CActorScratch *) bytes)->scale.y      = tmpY;
    p                                       = ((CActorScratch *) bytes)->menu;
    p[0xDC]                                 = 1;
    panelId                                 = ((CActorScratch *) bytes)->id;
    p                                       = ((CActorScratch *) bytes)->menu;
    *(u16 *) (p + 0xDE)                     = panelId;
    ((CActorScratch *) bytes)->scratchState = 1;
    CActorScratch_EraseStroke(self, p, panelId, 1);
}
