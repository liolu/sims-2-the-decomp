/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov016_0214ab84[];
extern u8 CTitleSceenMenu_Dtor[];
extern u8 CTitleSceenMenu_DeletingDtor[];
extern u8 CTitleSceenMenu_Stop[];
extern u8 CTitleSceenMenu_Update[];
extern u8 CTitleSceenMenu_Start[];

u32 gTitleImages[3]        = {0x1EC31EC3, 0x1EC51EC4, 0x1EC61EC3};
u32 data_ov016_0214ab9c[7] = {
    0x54433531, 0x656C7469, 0x65656353, 0x6E654D6E, 0x00000075, 0x00000000, (u32) &data_ov016_0214ab84};
u32 CTitleSceenMenu_vtable[10] = {(u32) &CTitleSceenMenu_Dtor,
                                  (u32) &CTitleSceenMenu_DeletingDtor,
                                  (u32) &CTitleSceenMenu_Start,
                                  (u32) &CTitleSceenMenu_Update,
                                  (u32) &CTitleSceenMenu_Stop,
                                  0x00000000,
                                  0x00000000,
                                  0x00000000,
                                  0x00000000,
                                  0x00000000};
