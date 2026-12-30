/* compiler: 1.2/sp2p3  */
#include "game.h"
/* IActorStylusSlider_Update from sims-2-the/src/auto/IActorStylusSlider_Update.cpp (same code in another game of this
 * workspace), reused by tools/donor_match.py */
typedef struct {
    s32 v;
} W;
struct VB {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
};
struct VA {
    virtual void f0();
    virtual void f1();
    virtual s32 f2(u8 *self, W a, W b);
};
typedef struct {
    s32 w[12];
} FR;
extern "C" {
extern u8 *gGame;
extern s32 gScreen;
extern u8 *gStylus;
extern void IActorStylusSlider_Drag(u8 *self);
extern void CActorSprite_Update(u8 *self);
extern void IActorStylusSlider_Update(u8 *arg0);
}

/* Updates a slider: follows the stylus, remembers the grab offset (+0xA4) and moves the knob while it is held. */
extern "C" void IActorStylusSlider_Update(u8 *slider) {
    FR f;
    u8 *stylus;
    s32 dragState;
    s32 touchX;
    s32 touchY;
    s32 *grabPtr;
    s32 t;
    VA *region;

    if (*(s32 *) (gGame + (gScreen << 5) + 0xdf0) != 0x32) {
        return;
    }
    stylus = gStylus;
    if (((u32) (((StylusState *) stylus)->touching << 29)) >> 31) {
        touchX                     = ((StylusState *) stylus)->x << 12;
        f.w[0]                     = touchX;
        f.w[4]                     = touchX;
        ((CActor *) slider)->pos.z = touchX;
        stylus                     = gStylus;
        touchY                     = ((StylusState *) stylus)->y << 12;
        f.w[1]                     = touchY;
        f.w[5]                     = touchY;
        ((CActor *) slider)->rot.x = touchY;
        dragState                  = ((CActor *) slider)->rot.y;
        switch (dragState) {
            case 1:
                IActorStylusSlider_Drag(slider);
                ((VB *) slider)->f6();
                break;
            case 0:
                region = *(VA **) (slider + 0x74);
                if (region->f2(slider, *(W *) &((CActor *) slider)->pos.z, *(W *) &((CActor *) slider)->rot.x) != 0) {
                    t                          = ((CActor *) slider)->pos.z;
                    f.w[6]                     = t;
                    ((CActor *) slider)->pos.x = t;
                    t                          = ((CActor *) slider)->rot.x;
                    f.w[7]                     = t;
                    ((CActor *) slider)->pos.y = t;
                    if (slider[0xa8] & 1) {
                        t       = ((CActor *) slider)->rot.x;
                        f.w[9]  = t;
                        f.w[2]  = *(s32 *) (slider + 0x54) - t;
                        grabPtr = &f.w[2];
                    } else {
                        t       = ((CActor *) slider)->pos.z;
                        f.w[10] = t;
                        f.w[3]  = *(s32 *) (slider + 0x50) - t;
                        grabPtr = &f.w[3];
                    }
                    t                        = *grabPtr;
                    f.w[8]                   = t;
                    *(s32 *) (slider + 0xa4) = t;
                    ((VB *) slider)->f5();
                    ((CActor *) slider)->rot.y = 1;
                } else {
                    ((CActor *) slider)->rot.y = 2;
                }
                break;
            case 2:
                break;
        }
    } else {
        if (((CActor *) slider)->rot.y == 1) {
            ((VB *) slider)->f7();
            region = *(VA **) (slider + 0x74);
            if (region->f2(slider, *(W *) &((CActor *) slider)->pos.z, *(W *) &((CActor *) slider)->rot.x) != 0) {
                ((VB *) slider)->f8();
            }
        }
        ((CActor *) slider)->rot.y = 0;
    }
    CActorSprite_Update(slider);
}
