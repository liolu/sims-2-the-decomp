/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ModelRes_Unload();

/* Destructor of a model resource: unloads it if a file is loaded and returns the object. */
s32 *ModelRes_Dtor(s32 *res) {
    if (*res != 0) {
        ModelRes_Unload(res);
    }
    return res;
}
