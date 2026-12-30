/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Actor_PlayAnim(void *o, s32 a, s32 b, s32 c, s32 d);
void NNSi_G3dModifyPolygonAttrMask(void *p, s32 v, s32 n);

/* 0x2A to 0x2D: play the object animations 0x27 to 0x2A; 0x2E: mirrors the character (negated X scale); 4: ends
 * the use. */
s32 CUseObjectController_OnMessage(CUseObjectController *self, s32 message) {
    volatile s32 scratch[13];
    s32 r;
    s32 animId;
    s32 t;
    s32 changed;
    enum {
        ZERO = 0
    } z;
    s32 scaleX;
    s32 scaleZ;
    s32 scaleY;
    s32 negX;
    u8 *modelData;
    CActor *character;

    switch (message) {
        case 0x2a:
        case 0x2b:
        case 0x2c:
        case 0x2d:
            r      = message - 0x2a;
            animId = 0x135;
            switch (r) {
                case 0:
                    animId = 0x27;
                    break;
                case 1:
                    animId = 0x28;
                    break;
                case 2:
                    animId = 0x29;
                    break;
                case 3:
                    animId = 0x2a;
                    break;
            }
            Actor_PlayAnim(self->targetObject, animId, 1, 1, 0);
            return 0;
        case 0x2e:
            character   = self->actor;
            scaleX      = *(volatile s32 *) ((u8 *) &character->scale.x);
            negX        = -scaleX;
            scratch[0]  = negX;
            scratch[3]  = negX;
            scratch[10] = negX;
            scaleY      = *(volatile s32 *) ((u8 *) &character->scale.y);
            scratch[11] = scaleY;
            scaleZ      = *(volatile s32 *) ((u8 *) &character->scale.z);
            scratch[12] = scaleZ;
            if ((t = *(volatile s32 *) ((u8 *) &character->scale.x), scratch[4] = t, negX != t) ||
                (t = *(volatile s32 *) ((u8 *) &character->scale.y), scratch[5] = t, scaleY != t) ||
                (t = *(volatile s32 *) ((u8 *) &character->scale.z), scratch[6] = t, scaleZ != t)) {
                changed = 1;
            } else {
                changed = 0;
            }
            if (changed != 0) {
                t                                              = scratch[10];
                scratch[7]                                     = t;
                *(volatile s32 *) ((u8 *) &character->scale.x) = t;
                t                                              = scratch[11];
                scratch[8]                                     = t;
                *(volatile s32 *) ((u8 *) &character->scale.y) = t;
                t                                              = scratch[12];
                scratch[9]                                     = t;
                *(volatile s32 *) ((u8 *) &character->scale.z) = t;
                character->transformDirty                      = 1;
            }
            z          = 0;
            scratch[1] = z;
            scratch[2] = z;
            character  = self->actor;
            if (*(volatile s32 *) ((u8 *) &character->scale.x) < z) {
                modelData = character->unk_1A8;
                NNSi_G3dModifyPolygonAttrMask(modelData + *(s32 *) (modelData + *(u16 *) (modelData + 0xe) + 0xc), 0, 0xc0);
            } else {
                modelData = character->unk_1A8;
                NNSi_G3dModifyPolygonAttrMask(modelData + *(s32 *) (modelData + *(u16 *) (modelData + 0xe) + 0xc), 1, 0xc0);
            }
            return 2;
        case 4:
            Actor_PlayAnim(self->actor, 0, 1, 1, 0);
            self->finished = 1;
            return 0;
        default:
            return 0;
    }
}
