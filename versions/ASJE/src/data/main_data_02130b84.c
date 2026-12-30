/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CArtGalleryPaintingController_GetParams[];
extern u8 CArtGalleryPaintingController_OnMessage[];
extern u8 CArtGalleryPaintingController_Update[];
extern u8 CArtGalleryPaintingController_SetParams[];
extern u8 CArtGalleryPaintingController_DeletingDtor[];
extern u8 CArtGalleryPaintingController_Dtor[];

u32 CArtGalleryPaintingController_vtable[8] = {(u32) &CArtGalleryPaintingController_Dtor,
                                               (u32) &CArtGalleryPaintingController_DeletingDtor,
                                               (u32) &CArtGalleryPaintingController_Update,
                                               (u32) &CArtGalleryPaintingController_SetParams,
                                               (u32) &CArtGalleryPaintingController_GetParams,
                                               (u32) &CController_OnDeactivate,
                                               (u32) &CController_OnActivate,
                                               (u32) &CArtGalleryPaintingController_OnMessage};
