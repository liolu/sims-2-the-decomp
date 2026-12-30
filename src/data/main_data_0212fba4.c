#include "m2c.h"
extern u8 CShape_Intersects[];
extern u8 CShape_GetPushDirection[];
extern u8 CShapeCubeRot_GetBounds[];
extern u8 CShapeCubeRot_UpdateTransform[];
extern u8 CShape_SetParams[];
u32 CShapeCubeRot_vtable[5] = {(u32) &CShape_Intersects, (u32) &CShape_GetPushDirection, (u32) &CShapeCubeRot_GetBounds,
                               (u32) &CShapeCubeRot_UpdateTransform, (u32) &CShape_SetParams};
