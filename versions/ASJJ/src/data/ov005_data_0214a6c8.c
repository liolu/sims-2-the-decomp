/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov005_0214a78c[];
extern u8 CHotelMusicMenu_Dtor[];
extern u8 CHotelMusicMenu_DeletingDtor[];
extern u8 CHotelMusicMenu_Stop[];
extern u8 CHotelMusicMenu_Update[];
extern u8 CHotelMusicMenu_Start[];

u32 CHotelMusicMenu_vtable[5] = {(u32) &CHotelMusicMenu_Dtor, (u32) &CHotelMusicMenu_DeletingDtor,
                                 (u32) &CHotelMusicMenu_Start, (u32) &CHotelMusicMenu_Update, (u32) &CHotelMusicMenu_Stop};
u32 gHotelMusics[30]          = {0x0C37582B, 0x0C37582C, 0x0C37582D, 0x00655801, 0x00675803, 0x00685804,
                                 0x00695805, 0x006A5806, 0x006B5807, 0x006C5808, 0x006D5809, 0x006E580A,
                                 0x006F580B, 0x0070580C, 0x0071580D, 0x0072580E, 0x007F5828, 0x06EA421F,
                                 0x06EB4220, 0x06EC4221, 0x06ED4022, 0x06EE4023, 0x06EF4024, 0x06F04825,
                                 0x06F14926, 0x00663017, 0x00583816, 0x0000582A, 0x00000000, (u32) &data_ov005_0214a78c};
