#include "m2c.h"
extern u8 CVRAMObject_IsLoaded[];
extern u8 CVRAMObject_Unload[];
extern u8 CVRAMObject_Load[];
extern u8 CVRAMObject_Reload[];
u32 CVRAMObject_vtable[4] = {(u32) &CVRAMObject_IsLoaded, (u32) &CVRAMObject_Load, (u32) &CVRAMObject_Unload,
                             (u32) &CVRAMObject_Reload};
