/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct VObj02028168 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7(s32, void *);
};

typedef struct Vec3_02028168 {
    s32 x;
    s32 y;
    s32 z;
} Vec3_02028168;

extern "C" void ControllerParams_Copy(void *, void *);

/* Sets up the script controller (type 0x18): copies position (+0x10), value +0x1C, mode (+0x22: 1 go, 2 look, 3
 * animate) and end script (+0x23), then sends itself message 0x3E. */
extern "C" void CScriptController_SetParams(u8 *self, u8 *params) {
    volatile Vec3_02028168 pos;
    s32 value;
    ControllerParams_Copy(self + 0x18, params);
    ((CScriptController *) self)->unk_34      = *(s32 *) (params + 0x1C);
    value                                     = *(s32 *) (params + 0x10);
    pos.x                                     = value;
    ((CScriptController *) self)->targetX     = value;
    value                                     = *(s32 *) (params + 0x14);
    pos.y                                     = value;
    ((CScriptController *) self)->targetY     = value;
    value                                     = *(s32 *) (params + 0x18);
    pos.z                                     = value;
    ((CScriptController *) self)->targetZ     = value;
    ((CScriptController *) self)->mode        = params[0x22];
    ((CScriptController *) self)->endScriptId = params[0x23];
    ((VObj02028168 *) self)->f7(0x3E, self + 0x18);
}
