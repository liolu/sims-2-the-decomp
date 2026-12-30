#include "m2c.h"
extern u8 CHotelMusicMenu_Dtor[];
extern u8 CHotelMusicMenu_Start[];
extern u8 CHotelMusicMenu_DeletingDtor[];
extern u8 CHotelMusicMenu_Update[];
u32 CHotelMusicMenu_vtable[4] = {(u32) &CHotelMusicMenu_Dtor, (u32) &CHotelMusicMenu_DeletingDtor,
                                 (u32) &CHotelMusicMenu_Start, (u32) &CHotelMusicMenu_Update};
