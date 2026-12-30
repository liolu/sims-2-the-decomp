/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct VA {
    virtual ~VA();
    virtual void f1();
};

extern "C" void CControllerManager_SendMessage(void *a, s32 b, void *c, s32 d);
extern "C" void CScene_SpawnGroup(void *a, s32 b);
extern "C" void Screen_PushCurrent(s32 a);
extern "C" void CScene_RunScript(void *a, s32 b);
extern "C" void Screen_PopCurrent(void);
extern "C" u8 *gWorld;

/* Closes the note: destroys the button, sends message 2 to the actor at +0x28, then spawns group +0x2E and runs
 * script +0x2F if non-zero. */
extern "C" void CNoteMenu_Stop(CNoteMenu *self) {
    VA *button;

    button = (VA *) self->button;
    if (button != 0) {
        delete button;
        self->button = 0;
    }
    if (self->notifyActor != 0) {
        CControllerManager_SendMessage((u8 *) self->notifyActor + 0x128, 2, 0, 2);
    }
    if (self->spawnGroupId != 0) {
        CScene_SpawnGroup(*(void **) (gWorld + 0xFC), self->spawnGroupId);
    }
    if (self->scriptId != 0) {
        Screen_PushCurrent(0);
        CScene_RunScript(*(void **) (gWorld + 0xFC), self->scriptId);
        Screen_PopCurrent();
    }
}
