#include "m2c.h"
extern u8 CPopupManager_OnVBlank[];
extern u8 CPopupManager_DeletingDtor[];
extern u8 CPopupManager_Dtor[];
u32 CPopupManager_vtable[3] = {(u32) &CPopupManager_Dtor, (u32) &CPopupManager_DeletingDtor, (u32) &CPopupManager_OnVBlank};
