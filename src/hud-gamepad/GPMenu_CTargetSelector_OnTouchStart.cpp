/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void *f7();
};

extern "C" void Sound_Play(s32);
extern "C" void GPMenu_CCore_SetPortrait(void *, u16, u16);
extern "C" void GPMenu_CTabInteract_ResetActions(void *);
extern "C" void GPMenu_CTabInteract_DrawTargetName(void *);
extern "C" M2C_UNK Actor_FaceActor(void *, void *, s32);
extern "C" void *gGame;
extern "C" void *gWorld;

/* Touch on a target icon: makes it the current target, refreshes the display and turns the player toward it. */
extern "C" void GPMenu_CTargetSelector_OnTouchStart(GPMenu_CTargetSelector *self) {
    volatile s32 scratch[9];
    void *tab;
    void *target;
    void *portrait;
    void *current;
    s32 var_r1;
    enum {
        A = 0x27000,
        B = 0x8B000,
        C = 0x97000,
        D = 0xB9000
    } ea, eb, ec, ed;

    ea         = A;
    scratch[0] = ea;
    scratch[4] = ea;
    if (self->pos.x < ea) {
        return;
    }
    eb         = B;
    scratch[1] = eb;
    scratch[5] = eb;
    if (self->pos.x > eb) {
        return;
    }
    ec         = C;
    scratch[2] = ec;
    scratch[6] = ec;
    if (self->pos.y < ec) {
        return;
    }
    ed         = D;
    scratch[3] = ed;
    scratch[7] = ed;
    if (self->pos.y > ed) {
        return;
    }
    target = (void *) self->scale.y;
    if (*(s32 *) ((u8 *) target + 4) != 1) {
        return;
    }
    tab = (void *) self->scale.x;
    if (*(void **) ((u8 *) (((GPMenu_CTabInteract *) tab)->core) + 0x6C) != NULL) {
        return;
    }
    if (((GPMenu_CTabInteract *) tab)->currentTarget == target) {
        return;
    }
    Sound_Play(0x16A);
    ((GPMenu_CTabInteract *) tab)->currentTarget = target;
    if (*(s32 *) ((u8 *) gGame + 8) == 0) {
        current = ((GPMenu_CTabInteract *) tab)->currentTarget;
        if ((current == NULL) || (*(void **) ((u8 *) (*(void **) current) + 0x130) == NULL) ||
            (*(s32 *) ((u8 *) current + 4) == 2)) {
            GPMenu_CCore_SetPortrait(((GPMenu_CTabInteract *) tab)->core, 0xFFFF, 0xFFFF);
        } else {
            portrait = ((VA *) *(void **) ((u8 *) (*(void **) current) + 0x130))->f7();
            GPMenu_CCore_SetPortrait(((GPMenu_CTabInteract *) tab)->core, *(u16 *) ((u8 *) portrait + 0xA),
                                     *(u16 *) ((u8 *) portrait + 0xC));
        }
        GPMenu_CTabInteract_ResetActions(tab);
        GPMenu_CTabInteract_DrawTargetName(tab);
    } else {
        ((GPMenu_CTabInteract *) tab)->needsRefresh = 1;
    }
    if (*(void **) ((u8 *) (((GPMenu_CTabInteract *) tab)->core) + 0x6C) != NULL) {
        return;
    }
    Actor_FaceActor(*(void **) ((u8 *) gWorld + 0xF8), *(void **) ((GPMenu_CTabInteract *) tab)->currentTarget, 0);
}
