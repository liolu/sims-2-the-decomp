/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CMooGooIntro_Dtor[];
extern u8 CMooGooIntro_DeletingDtor[];
extern u8 CMooGooIntro_Stop[];
extern u8 CMooGooIntro_Update[];
extern u8 CMooGooIntro_Start[];

u32 CMooGooIntro_vtable[6] = {(u32) &CMooGooIntro_Dtor,   (u32) &CMooGooIntro_DeletingDtor, (u32) &CMooGooIntro_Start,
                              (u32) &CMooGooIntro_Update, (u32) &CMooGooIntro_Stop,         0x00000000};
