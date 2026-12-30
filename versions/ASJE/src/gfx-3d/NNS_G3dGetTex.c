#include "m2c.h"

/* Returns the texture block of model file file, or NULL if it has none. */
void *NNS_G3dGetTex(void *file) {
    void *temp_r3;
    void *var_r0;

    temp_r3 = file + M2C_FIELD(file, u16 *, 0xC);
    if (M2C_FIELD(file, u16 *, 0xE) == 1) {
        if (M2C_FIELD(file, s32 *, 0) == 0x30585442) {
            var_r0 = file + M2C_FIELD(temp_r3, s32 *, 0);
        } else {
            var_r0 = NULL;
        }
        return var_r0;
    }
    return file + M2C_FIELD(temp_r3, s32 *, 4);
}
