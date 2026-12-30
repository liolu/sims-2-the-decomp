/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CCommunicationErrorMenu_Dtor[];
extern u8 CCommunicationErrorMenu_DeletingDtor[];
extern u8 CCommunicationErrorMenu_Stop[];
extern u8 CCommunicationErrorMenu_Update[];
extern u8 CCommunicationErrorMenu_Start[];

u32 CCommunicationErrorMenu_vtable[5] = {(u32) &CCommunicationErrorMenu_Dtor, (u32) &CCommunicationErrorMenu_DeletingDtor,
                                         (u32) &CCommunicationErrorMenu_Start, (u32) &CCommunicationErrorMenu_Update,
                                         (u32) &CCommunicationErrorMenu_Stop};
