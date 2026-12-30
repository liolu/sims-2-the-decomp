/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    volatile s32 w[6];
    u8 buf[0x3c];
    s32 d[3];
} Fr;

extern GameWorld *gWorld;
extern u8 *gState;
extern s32 gScreen;
extern u8 gActorLists;

void CAnimationControllerParams_Ctor(...);
void ControllerParams_Dtor(...);
s32 CActorHero_GetVoiceSound(...);
void Actor_PushController(...);
void *CListManager_GetHead(...);
void Vec3_LengthSq(...);
void CControllerManager_SendMessage(...);

/* Makes the player shout (animation 0x9C, voice 0x13) and sends message 0x44 to all goons within 30 units. */
void CCrimeController_ScareGoons(CCrimeController *self) {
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

    CAnimationControllerParams_Ctor(frame.buf);
    *(u16 *) (frame.buf + 0x30) = 0x9C;
    *(s32 *) (frame.buf + 0x10) = CActorHero_GetVoiceSound(gWorld->player, 0x13);
    Actor_PushController(self->actor, 3, frame.buf, self);
    node = (u8 *) CListManager_GetHead(gScreen * 0x34 + (s32) &gActorLists);
    if (node != 0) {
        do {
            goon = *(u8 **) node;
            if (*(u16 *) (goon + 0xC) == 2 && *(s32 *) (gState + *(u16 *) (goon + 0xA) * 0x2C + 0x21f4) == 9) {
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
                    CControllerManager_SendMessage(goon + 0x128, 0x44, 0, 2);
                }
            }
            node = *(u8 **) (node + 4);
        } while (node != 0);
    }
    ControllerParams_Dtor(frame.buf);
}
