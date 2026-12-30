/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    volatile s32 w[6];
    s32 d[3];
} Fr;

extern u8 *gState;
extern s32 gScreen;
extern u8 gActorLists;

void *CListManager_GetHead(...);
void Vec3_LengthSq(...);
void CControllerManager_SendMessage(...);

/* Lights the scare button (menu +4) if a goon not yet scared (state 0x47 zero) whose state 0x49 is zero is within
 * 30 units. */
void CCrimeController_UpdateScareButton(CCrimeController *self) {
    s32 available;
    Fr frame;
    u8 *node;
    u8 *goon;
    CActor *hero;
    s32 *heroPos;
    s32 *goonPos;
    s32 heroX;
    s32 heroY;
    s32 heroZ;
    s32 deltaX;
    s32 deltaY;
    s32 deltaZ;
    s32 *distSq;
    u8 done;
    u8 scared;

    available = 0;
    node      = (u8 *) CListManager_GetHead(gScreen * 0x34 + (s32) &gActorLists);
    if (node != 0) {
        do {
            goon = *(u8 **) node;
            if (*(u16 *) (goon + 0xC) == 2 && *(s32 *) (gState + *(u16 *) (goon + 0xA) * 0x2C + 0x21EC) == 9) {
                frame.w[1] = 0x384000;
                frame.w[2] = 0x384000;
                hero       = self->actor;
                goonPos    = (s32 *) (goon + 0x78);
                heroPos    = (s32 *) &hero->pos.x;
                heroZ      = heroPos[2];
                frame.w[5] = heroZ;
                deltaZ     = goonPos[2];
                heroY      = heroPos[1];
                frame.w[4] = heroY;
                deltaZ     = deltaZ - heroZ;
                deltaY     = goonPos[1] - heroY;
                heroX      = hero->pos.x;
                frame.w[3] = heroX;
                deltaX     = *(s32 *) (goon + 0x78) - heroX;
                frame.d[0] = deltaX;
                frame.d[1] = deltaY;
                frame.d[2] = deltaZ;
                distSq     = (s32 *) &frame;
                Vec3_LengthSq(distSq, frame.d);
                if (distSq[0] < frame.w[2]) {
                    done = 0;
                    CControllerManager_SendMessage(goon + 0x128, 0x49, &done, 2);
                    if (done == 0) {
                        scared = 1;
                        CControllerManager_SendMessage(goon + 0x128, 0x47, &scared, 2);
                        if (scared == 0) {
                            available = 1;
                            break;
                        }
                    }
                }
            }
            node = *(u8 **) (node + 4);
        } while (node != 0);
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    *(u8 *) (((u8 *) self->shared) + 4) = available;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}
