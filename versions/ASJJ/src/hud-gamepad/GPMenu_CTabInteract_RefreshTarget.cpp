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

extern "C" void Screen_PushCurrent(s32);
extern "C" void Screen_PopCurrent(void);
extern "C" M2C_UNK GPMenu_CCore_SetPortrait(s32, u16, u16);
extern "C" M2C_UNK GPMenu_CTabInteract_ResetActions(void *);
extern "C" M2C_UNK GPMenu_CTabInteract_DrawTargetName(void *);
extern "C" void *gGame;

/* If actor actor is the current target, reloads its image, name and actions; postponed (+0x31D) if a popup is
 * open. */
extern "C" void GPMenu_CTabInteract_RefreshTarget(void *self, s32 actor) {
    void *current;
    void *target;
    void *interactable;
    void *portrait;

    current = ((GPMenu_CTabInteract *) self)->currentTarget;
    if (current == NULL) {
        return;
    }
    if ((s32) * (void **) current != actor) {
        return;
    }
    Screen_PushCurrent(1);
    if (*(s32 *) ((u8 *) gGame + 8) == 0) {
        target = ((GPMenu_CTabInteract *) self)->currentTarget;
        if ((target == NULL) || ((interactable = *(void **) ((u8 *) (*(void **) target) + 0x130)) == NULL) ||
            (*(s32 *) ((u8 *) target + 4) == 2)) {
            GPMenu_CCore_SetPortrait((s32) ((GPMenu_CTabInteract *) self)->core, 0xFFFF, 0xFFFF);
        } else {
            portrait = ((VA *) interactable)->f7();
            GPMenu_CCore_SetPortrait((s32) ((GPMenu_CTabInteract *) self)->core, *(u16 *) ((u8 *) portrait + 0xA),
                                     *(u16 *) ((u8 *) portrait + 0xC));
        }
        GPMenu_CTabInteract_ResetActions(self);
        GPMenu_CTabInteract_DrawTargetName(self);
    } else {
        ((GPMenu_CTabInteract *) self)->needsRefresh = 1;
    }
    Screen_PopCurrent();
}
