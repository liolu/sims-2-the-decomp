/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ModelRes_Dtor(s32);

/* Destructor of the 3D model: destroys its resource at +0x58 and returns the object. */
s32 Model_Dtor(s32 model) {
    ModelRes_Dtor(model + 0x58);
    return model;
}
