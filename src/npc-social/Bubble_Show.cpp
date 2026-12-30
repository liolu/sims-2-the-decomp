/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual void f1();
};

extern "C" {
void Actor_PlayAnim(...);
void CModelAnimActor_EnableControllers(...);
void *CActorObject_CtorFromId(...);
void *Mem_New(...);
void Bubble_SetPosition(...);
void Bubble_LoadImage(...);

/* Shows bubble bubble above the actor actor: type = type (0 to 4), image = image number, duration = duration in
 * frames, 0 = no limit. */
void Bubble_Show(u8 *bubble, s32 actor, s32 type, s32 image, u16 duration) {
    s32 animId;
    s32 objectId;
    u32 active;
    u32 typeBits;
    void *oldModel;
    u8 *newModel;
    u8 *model;
    u8 *modelPtr;

    active = (u32) (((Bubble *) bubble)->flags << 0x1F) >> 0x1F;
    if (active != 0 && active == 1) {
        oldModel = *(void **) bubble;
        if (oldModel != NULL) {
            if (oldModel != NULL) {
                ((VC0 *) oldModel)->f1();
            }
            *(void **) bubble = 0;
        }
        ((Bubble *) bubble)->flags = (u16) (((Bubble *) bubble)->flags & ~1);
    }
    animId = 0x135;
    switch (type) {
        case 3:
            animId   = 0;
            objectId = image + 0x10B;
            break;
        default:
            objectId = 0x10A;
            break;
    }
    newModel = (u8 *) Mem_New(0x214, 3, 4);
    if (newModel != NULL) {
        newModel = (u8 *) CActorObject_CtorFromId(newModel, objectId);
    }
    *(u8 **) bubble = newModel;
    model           = *(u8 **) bubble;
    if (model == NULL) {
        return;
    }
    *(s16 *) (model + 0xC)  = 0xE;
    modelPtr                = *(u8 **) bubble;
    *(s32 *) (modelPtr + 4) = *(s32 *) (modelPtr + 4) & ~4;
    CModelAnimActor_EnableControllers(*(void **) bubble, 0);
    if (animId != 0x135) {
        Actor_PlayAnim(*(void **) bubble, animId, 0, 1, 0);
    }
    typeBits                      = (u16) type;
    ((Bubble *) bubble)->flags    = (u16) ((((Bubble *) bubble)->flags & ~1) | 1);
    ((Bubble *) bubble)->flags    = (u16) ((((Bubble *) bubble)->flags & ~0x1E) | ((typeBits & 0xF) * 2));
    ((Bubble *) bubble)->imageNum = image;
    ((Bubble *) bubble)->duration = duration;
    if (((u32) (((Bubble *) bubble)->flags << 0x1B) >> 0x1C) == 1) {
        ((Bubble *) bubble)->blinkTimer = 0x10;
    }
    Bubble_SetPosition(bubble, actor + 0x78);
    Bubble_LoadImage(bubble);
}
}
