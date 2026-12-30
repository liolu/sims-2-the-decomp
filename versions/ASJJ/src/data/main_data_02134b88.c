/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CVRAMObject_Reload[];
extern u8 CVRAMObject_IsLoaded[];
extern u8 CNNSG3dResTex_Unload[];
extern u8 CNNSG3dResTex_Load[];

u32 CNNSG3dResTex_vtable[4] = {(u32) &CVRAMObject_IsLoaded, (u32) &CNNSG3dResTex_Load, (u32) &CNNSG3dResTex_Unload,
                               (u32) &CVRAMObject_Reload};
