/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void **CControllerManager_FindByType();

/* Finds a controller by type and returns its parameters through GetParams, or 0 if absent. */
s32 CControllerManager_GetParamsOfType(void) {
    s32 var_r4;
    void **byType;

    var_r4 = 0;
    byType = CControllerManager_FindByType();
    if (byType != NULL) {
        var_r4 = M2C_FIELD(*byType, s32(**)(), 0x10)(byType);
    }
    return var_r4;
}
