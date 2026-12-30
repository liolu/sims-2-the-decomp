/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CUseFridgeControllerParams_Ctor(void *p);
void CControllerManager_SendMessage(void *a, s32 b, void *c, s32 d);
void ControllerParams_Dtor(void *p);
void CAnimationControllerParams_Ctor(void *p);
void CSFXControllerParams_Ctor(void *p);
void CWaitForControllerParams_Ctor(void *p);
void Actor_PushController(void *obj, s32 kind, void *buf, s32 zero);

typedef struct {
    volatile s32 v1[3];
    volatile s32 v2[3];
    volatile s32 v3[3];
    u8 buf24[0x18];
    u8 buf3c[0x18];
    u8 buf54[0x3c];
    u8 buf90[0x28];
    u8 bufB8[0x4c];
} Fr;

/* Messages 10 and 11: the Sim (simOrAnim) uses the fridge (controller 32, mode 0 meal or 1 drink); 0x20 plays the
 * opening 0x87 or closing 0x88 with their sounds. */
s32 CFridgeController_OnMessage(CFridgeController *self, s32 message, s32 simOrAnim) {
    Fr frame;
    CActor *fridge;
    u8 *posPtr;
    s32 posX, posY, posZ;

    switch (message) {
        case 10:
            CUseFridgeControllerParams_Ctor(frame.buf24);
            *(s32 *) (frame.buf24 + 0x10) = (s32) self->actor;
            *(u8 *) (frame.buf24 + 0x14)  = 0;
            CControllerManager_SendMessage((u8 *) simOrAnim + 0x128, 0xe, frame.buf24, 2);
            ControllerParams_Dtor(frame.buf24);
            return 2;
        case 11:
            CUseFridgeControllerParams_Ctor(frame.buf3c);
            *(s32 *) (frame.buf3c + 0x10) = (s32) self->actor;
            *(u8 *) (frame.buf3c + 0x14)  = 1;
            CControllerManager_SendMessage((u8 *) simOrAnim + 0x128, 0xe, frame.buf3c, 2);
            ControllerParams_Dtor(frame.buf3c);
            return 2;
        case 0x20:
            CAnimationControllerParams_Ctor(frame.buf54);
            CSFXControllerParams_Ctor(frame.buf90);
            CWaitForControllerParams_Ctor(frame.bufB8);
            if (simOrAnim == 0x88) {
                fridge                        = self->actor;
                posPtr                        = (u8 *) &fridge->pos.x;
                posX                          = fridge->pos.x;
                frame.v1[0]                   = posX;
                *(s32 *) (frame.buf90 + 0x18) = posX;
                posY                          = *(s32 *) (posPtr + 4);
                frame.v1[1]                   = posY;
                *(s32 *) (frame.buf90 + 0x1c) = posY;
                posZ                          = *(s32 *) (posPtr + 8);
                frame.v1[2]                   = posZ;
                *(s32 *) (frame.buf90 + 0x20) = posZ;
                *(u16 *) (frame.buf90 + 0x12) = 0xbb;
                *(s32 *) (frame.buf90 + 0x24) = 0;
                Actor_PushController(self->actor, 0x2d, frame.buf90, 0);
                *(u16 *) (frame.buf90 + 0x12) = 0x2a0;
                *(u8 **) (frame.buf90 + 0x24) = (u8 *) self + 0x28;
                Actor_PushController(self->actor, 0x2d, frame.buf90, 0);
            }
            *(u16 *) (frame.buf54 + 0x30) = simOrAnim;
            Actor_PushController(self->actor, 3, frame.buf54, 0);
            if (simOrAnim == 0x87) {
                fridge                        = self->actor;
                posPtr                        = (u8 *) &fridge->pos.x;
                posX                          = fridge->pos.x;
                frame.v2[0]                   = posX;
                *(s32 *) (frame.buf90 + 0x18) = posX;
                posY                          = *(s32 *) (posPtr + 4);
                frame.v2[1]                   = posY;
                *(s32 *) (frame.buf90 + 0x1c) = posY;
                posZ                          = *(s32 *) (posPtr + 8);
                frame.v2[2]                   = posZ;
                *(s32 *) (frame.buf90 + 0x20) = posZ;
                *(u16 *) (frame.buf90 + 0x12) = 0xbd;
                *(s32 *) (frame.buf90 + 0x24) = 0;
                Actor_PushController(self->actor, 0x2d, frame.buf90, 0);
                *(u16 *) (frame.buf90 + 0x12) = 0xbc;
                fridge                        = self->actor;
                posPtr                        = (u8 *) &fridge->pos.x;
                posX                          = fridge->pos.x;
                frame.v3[0]                   = posX;
                *(s32 *) (frame.buf90 + 0x18) = posX;
                posY                          = *(s32 *) (posPtr + 4);
                frame.v3[1]                   = posY;
                *(s32 *) (frame.buf90 + 0x1c) = posY;
                posZ                          = *(s32 *) (posPtr + 8);
                frame.v3[2]                   = posZ;
                *(s32 *) (frame.buf90 + 0x20) = posZ;
                *(u8 **) (frame.buf90 + 0x24) = (u8 *) self + 0x28;
                Actor_PushController(self->actor, 0x2d, frame.buf90, 0);
                *(u16 *) (frame.bufB8 + 0x1c) = 0xd;
                *(u16 *) (frame.bufB8 + 0x30) = 0x135;
                Actor_PushController(self->actor, 9, frame.bufB8, 0);
            }
            ControllerParams_Dtor(frame.bufB8);
            ControllerParams_Dtor(frame.buf90);
            ControllerParams_Dtor(frame.buf54);
            return 0;
    }
    return 0;
}
