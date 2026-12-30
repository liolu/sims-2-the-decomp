#include "m2c.h"
extern u8 CVRAMObject_IsLoaded[];
extern u8 CVRAMImage_Unload[];
extern u8 CVRAMImage_Load[];
extern u8 CVRAMImage_Reload[];
u32 CVRAMImage_vtable[4] = {(u32) &CVRAMObject_IsLoaded, (u32) &CVRAMImage_Load, (u32) &CVRAMImage_Unload,
                            (u32) &CVRAMImage_Reload};
