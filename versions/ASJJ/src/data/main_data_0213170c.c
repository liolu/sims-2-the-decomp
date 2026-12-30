/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0213161c[];
extern u8 COptionPageConcept_Dtor[];
extern u8 COptionPageConcept_DeletingDtor[];
extern u8 IOptionPage_Update[];
extern u8 COptionPageConcept_Close[];
extern u8 COptionPageConcept_Open[];

u32 COptionPageConcept_vtable[7] = {(u32) &COptionPageConcept_Dtor,
                                    (u32) &COptionPageConcept_DeletingDtor,
                                    (u32) &COptionPageConcept_Open,
                                    (u32) &COptionPageConcept_Close,
                                    (u32) &IOptionPage_Update,
                                    0x00000000,
                                    (u32) &data_0213161c};
