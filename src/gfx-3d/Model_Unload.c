/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ModelRes_Unload();

/* Unloads the model's resource (+0x58) and marks the model as not loaded. */
void Model_Unload(s8 *model) {
    ModelRes_Unload(model + 0x58);
    *model = 0;
}
