/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020187BCObj Func020187BCObj;

typedef struct Func020187BCVtable {
    u8 unk_00[0x10];
    s32 (*unk_10)(Func020187BCObj *);
} Func020187BCVtable;

struct Func020187BCObj {
    Func020187BCVtable *vtable;
};

Func020187BCObj *CControllerManager_FindByType();

/* Finds a controller by type and returns its parameters through GetParams, or 0 if absent. */
s32 CControllerManager_GetParamsOfType(void) {
    s32 result;
    Func020187BCObj *controller;

    result     = 0;
    controller = CControllerManager_FindByType();
    if (controller != NULL) {
        result = controller->vtable->unk_10(controller);
    }
    return result;
}
