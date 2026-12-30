#include "m2c.h"

extern void *data_02149b28;

/* MSL C++ runtime function: registers a global object so that its destructor runs at exit. */
void __register_global_object(s32 object, s32 destructor, void *chainNode) {
    M2C_FIELD(chainNode, void **, 0) = (void *) data_02149b28;
    M2C_FIELD(chainNode, s32 *, 4)   = destructor;
    M2C_FIELD(chainNode, s32 *, 8)   = object;
    data_02149b28                    = chainNode;
}
