/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CVideoScreenMenu_Dtor[];
extern u8 CVideoScreenMenu_DeletingDtor[];
extern u8 CVideoScreenMenu_Stop[];
extern u8 CVideoScreenMenu_Update[];
extern u8 CVideoScreenMenu_Start[];

u32 CVideoScreenMenu_vtable[5] = {(u32) &CVideoScreenMenu_Dtor, (u32) &CVideoScreenMenu_DeletingDtor,
                                  (u32) &CVideoScreenMenu_Start, (u32) &CVideoScreenMenu_Update, (u32) &CVideoScreenMenu_Stop};
