/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 pad[0x1F8];
    u16 f0 : 1;
} Obj;
typedef struct {
    u8 pad[4];
    Obj *obj;
    u8 pad2[0x32];
    u8 state;
    u8 idx;
} Self;
s32 CControllerManager_HasController(void *, s32, s32);
s32 CActor_GetBasicAnim(Obj *, s32);
void Actor_PlayAnim(Obj *, s32, s32, s32, s32);
void CScene_RunScript(void *, s32);
extern GameWorld *gWorld;

/* In mode 1, runs the end script (+0x3B) once the path is finished; in mode 3, restarts the basic animation when
 * it ends. */
void CScriptController_Update(Self *self) {
    switch (self->state) {
        case 1:
            if (CControllerManager_HasController((u8 *) self->obj + 0xE0, 0x1B, 0) == 0 && self->idx != 0xFF) {
                CScene_RunScript(gWorld->scene, self->idx);
                self->idx = 0xFF;
                Actor_PlayAnim(self->obj, CActor_GetBasicAnim(self->obj, 1), 1, 1, 0);
            }
            break;
        case 2:
            break;
        case 3:
            if (self->obj->f0 == 1) {
                Actor_PlayAnim(self->obj, CActor_GetBasicAnim(self->obj, 1), 1, 1, 0);
            }
            break;
    }
}
