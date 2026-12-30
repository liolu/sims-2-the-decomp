/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern "C" {
void CActorSprite_SetFrame(void *, s32);
void Sound_Play(s32);
void GPMenu_CTabRelations_ShowNpc(void *);
}

struct FX {
    s32 v;
};

struct VA {
    virtual void f0();
    virtual void f1();
    virtual s32 f2(void *a, FX b, FX c);
};

/* Held arrow of the Relations tab: changes character about every 4 frames with sound 0x161. */
extern "C" void GPMenu_CButtonArrow_OnTouchMove(u8 *self) {
    s32 isInside;
    s32 index;
    s32 repeatTimer;
    u8 *tmp;
    s32 npcCount;
    u16 direction;
    FX *touchX;
    FX *touchY;

    tmp      = (u8 *) ((GPMenu_CButtonArrow *) self)->touchRegion;
    touchX   = (FX *) &((GPMenu_CButtonArrow *) self)->pos.z;
    touchY   = (FX *) &((GPMenu_CButtonArrow *) self)->rot.x;
    isInside = ((VA *) tmp)->f2(self, *touchX, *touchY);
    if (isInside != 0) {
        CActorSprite_SetFrame(self, 1);
        repeatTimer                             = ((GPMenu_CButtonArrow *) self)->scale.y;
        ((GPMenu_CButtonArrow *) self)->scale.y = repeatTimer - 1;
        if (repeatTimer != 0) {
            return;
        }
        Sound_Play(0x161);
        tmp       = (u8 *) ((GPMenu_CButtonArrow *) self)->scale.x;
        direction = ((GPMenu_CButtonArrow *) self)->id;
        npcCount  = *(s32 *) (tmp + 0x1C);
        if (npcCount != 0) {
            if (direction == 0) {
                *(s32 *) (tmp + 0x24) -= 1;
            } else {
                *(s32 *) (tmp + 0x24) += 1;
            }
            index = *(s32 *) (tmp + 0x24);
            if (index < 0) {
                *(s32 *) (tmp + 0x24) = 0;
            } else if (index >= *(s32 *) (tmp + 0x1C)) {
                *(s32 *) (tmp + 0x24) = *(s32 *) (tmp + 0x1C) - 1;
            } else {
                GPMenu_CTabRelations_ShowNpc(tmp);
            }
        }
        ((GPMenu_CButtonArrow *) self)->scale.y = 4;
    } else {
        CActorSprite_SetFrame(self, 0);
        ((GPMenu_CButtonArrow *) self)->scale.y = 0;
    }
}
