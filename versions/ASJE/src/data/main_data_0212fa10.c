/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f960[];
extern u8 CShapeCube_UpdateTransform[];
extern u8 CShapeCube_GetBounds[];
extern u8 CShape_SetParams[];
extern u8 CShape_GetPushDirection[];
extern u8 CShape_Intersects[];

u32 CShapeCube_vtable[7] = {(u32) &CShape_Intersects,    (u32) &CShape_GetPushDirection,
                            (u32) &CShapeCube_GetBounds, (u32) &CShapeCube_UpdateTransform,
                            (u32) &CShape_SetParams,     0x00000000,
                            (u32) &data_0212f960};
