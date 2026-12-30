/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IActorStylusRegion_DeletingDtor[];
extern u8 IActorStylusRegion_Dtor[];

u32 IActorStylusRegion_vtable[3] = {(u32) &IActorStylusRegion_Dtor, (u32) &IActorStylusRegion_DeletingDtor, 0x00000000};
