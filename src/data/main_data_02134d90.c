/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02134dd8[];
extern u8 CArtGallery_DeletingDtor_Thunk[];
extern u8 CArtGallery_OnVBlank_Thunk[];
extern u8 CArtGallery_Dtor_Thunk[];

u32 data_02134d90[5] = {(u32) &CArtGallery_Dtor_Thunk, (u32) &CArtGallery_DeletingDtor_Thunk,
                        (u32) &CArtGallery_OnVBlank_Thunk, 0x00000000, (u32) &data_02134dd8};
