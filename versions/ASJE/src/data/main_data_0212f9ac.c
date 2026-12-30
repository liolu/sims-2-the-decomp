/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CObjBgCollision_DeletingDtor[];
extern u8 CObjBgCollision_Dtor[];

u32 CObjBgCollision_vtable[2] = {(u32) &CObjBgCollision_Dtor, (u32) &CObjBgCollision_DeletingDtor};
