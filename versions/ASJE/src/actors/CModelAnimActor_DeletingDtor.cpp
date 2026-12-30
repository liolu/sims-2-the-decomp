/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual M2C_UNK f7();
};
struct VC1 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual M2C_UNK f7();
};
struct VC2 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual M2C_UNK f7();
};

extern "C" M2C_UNK CActorCharacter_InitBehaviour(...);
extern "C" M2C_UNK CActorObject_InitBehaviour(...);
extern "C" M2C_UNK CActorPhysics_BaseDtor(...);
extern "C" M2C_UNK CControllerManager_Dtor(...);
extern "C" M2C_UNK Mem_Delete(...);
extern "C" M2C_UNK ModelAnim_Dtor(...);
extern "C" M2C_UNK Sound_Stop(...);
extern "C" M2C_UNK CModelAnimActor_vtable;

/* CModelAnimActor deleting destructor: same sound, interaction and model cleanup, then frees memory. */
extern "C" void *CModelAnimActor_DeletingDtor(void *self) {
    u16 userType;
    void **interactable;
    void *user;
    void *userActor;

    ((CModelAnimActor *) self)->vtable = &CModelAnimActor_vtable;
    Sound_Stop(((CModelAnimActor *) self)->soundHandle);
    interactable = (void **) ((CModelAnimActor *) self)->interactable;
    if (interactable != NULL) {
        if (interactable != NULL) {
            ((VC0 *) interactable)->f1();
        }
        ((CModelAnimActor *) self)->interactable = 0;
    }
    user = ((CModelAnimActor *) self)->user;
    if (user != NULL) {
        M2C_FIELD(user, s32 *, 0x134) = 0;
        userActor                     = ((CModelAnimActor *) self)->user;
        userType                      = M2C_FIELD(userActor, u16 *, 0xC);
        switch (userType) {                        /* irregular */
            case 1:
            case 2:
                ((VC0 *) ((u8 *) userActor + 0xE0))->f7();
                CActorCharacter_InitBehaviour(((CModelAnimActor *) self)->user);
                break;
            case 11:
                ((VC1 *) ((u8 *) userActor + 0xE0))->f7();
                CActorObject_InitBehaviour(((CModelAnimActor *) self)->user, 1);
                break;
        }
        ((CModelAnimActor *) self)->user = 0;
    }
    ((VC2 *) ((u8 *) self + 0xE0))->f7();
    ModelAnim_Dtor((u8 *) &((CModelAnimActor *) self)->model);
    CControllerManager_Dtor((u8 *) self + 0xE0);
    CActorPhysics_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
