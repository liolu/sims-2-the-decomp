/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02134c98[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_Update[];
extern u8 CArrowButton_Dtor[];
extern u8 CArrowButton_DeletingDtor[];
extern u8 CArrowButton_OnTouchStart[];
extern u8 CArrowButton_OnTouchMove[];
extern u8 CArrowButton_OnTouchEnd[];
extern u8 CArrowButton_OnClick[];
extern u8 CArtGallery_DeletingDtor_Thunk[];
extern u8 CArtGallery_OnVBlank_Thunk[];
extern u8 CArtGallery_Dtor_Thunk[];

u32 data_02134c50[5]       = {(u32) &CArtGallery_Dtor_Thunk, (u32) &CArtGallery_DeletingDtor_Thunk,
                              (u32) &CArtGallery_OnVBlank_Thunk, 0x00000000, (u32) &data_02134c98};
u32 CArrowButton_vtable[9] = {
    (u32) &CArrowButton_Dtor,        (u32) &CArrowButton_DeletingDtor, (u32) &IActorStylus_Update,
    (u32) &CActorSprite_Draw,        (u32) &CActorSprite_DrawOam,      (u32) &CArrowButton_OnTouchStart,
    (u32) &CArrowButton_OnTouchMove, (u32) &CArrowButton_OnTouchEnd,   (u32) &CArrowButton_OnClick};
