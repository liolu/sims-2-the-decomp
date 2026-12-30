/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02134d48[];
extern u8 CArtGallery_DeletingDtor[];
extern u8 CArtGallery_Dtor[];
extern u8 CArtGallery_OnVBlank[];
extern u8 CArtGallery_Stop[];
extern u8 CArtGallery_Update[];
extern u8 CArtGallery_Start[];

u32 CArtGallery_vtable[8] = {(u32) &CArtGallery_Dtor,
                             (u32) &CArtGallery_DeletingDtor,
                             (u32) &CArtGallery_Start,
                             (u32) &CArtGallery_Update,
                             (u32) &CArtGallery_Stop,
                             (u32) &CArtGallery_OnVBlank,
                             0xFFFFFFDC,
                             (u32) &data_02134d48};
