/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov015_0214a9ec[];
extern u8 CTextConversationMenu_Dtor[];
extern u8 CTextConversationMenu_DeletingDtor[];
extern u8 CTextConversationMenu_Stop[];
extern u8 CTextConversationMenu_Update[];
extern u8 CTextConversationMenu_Start[];

u32 data_ov015_0214a9f8[8]           = {0x54433132, 0x43747865, 0x65766E6F, 0x74617372,
                                        0x4D6E6F69, 0x00756E65, 0x00000000, (u32) &data_ov015_0214a9ec};
u32 CTextConversationMenu_vtable[10] = {(u32) &CTextConversationMenu_Dtor,
                                        (u32) &CTextConversationMenu_DeletingDtor,
                                        (u32) &CTextConversationMenu_Start,
                                        (u32) &CTextConversationMenu_Update,
                                        (u32) &CTextConversationMenu_Stop,
                                        0x00000000,
                                        0x00000000,
                                        0x00000000,
                                        0x00000000,
                                        0x00000000};
