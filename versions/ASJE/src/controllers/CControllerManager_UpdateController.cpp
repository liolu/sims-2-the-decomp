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
};

extern "C" void CController_SaveCurrentAnim(void *arg0);
extern "C" void CControllerManager_KillChildren(void *arg0, void *arg1);

/* Activates controller controller if needed, calls Update, then kills its children and deactivates it if finished
 * (+0x13) or killed (+0x12 bit 0). Returns 1 if it is still alive. */
extern "C" s32 CControllerManager_UpdateController(u8 *self, VA *controller) {
    u8 *p;
    s32 isDead;

    p = (u8 *) controller;
    if ((void *) ((CControllerManager *) self)->ownerActor == 0) {
        return 0;
    }
    isDead = (p[0x13] != 0) || ((p[0x12] & 1) != 0);
    if (isDead == 0) {
        if (p[0x15] == 0) {
            CController_SaveCurrentAnim(controller);
            controller->f6();
            p[0x15] = 1;
        }
        controller->f2();
    }
    isDead = (p[0x13] != 0) || ((p[0x12] & 1) != 0);
    if (isDead != 0) {
        CControllerManager_KillChildren(self, controller);
        controller->f5();
        p[0x15] = 0;
        p[0x12] = p[0x12] | 1;
    }
    isDead = (p[0x13] != 0) || ((p[0x12] & 1) != 0);
    return isDead == 0;
}
