/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0211fe7c[];
extern u8 data_0211fe94[];
extern u8 data_0211feac[];
extern u8 data_0211fec4[];
extern u8 data_0211fedc[];
extern u8 data_0211fef4[];
extern u8 data_0211ff0c[];
extern u8 data_0211ff24[];
extern u8 data_0211ff3c[];
extern u8 data_0211ff54[];
extern u8 data_0211ff6c[];
extern u8 data_0211ff84[];
extern u8 data_0211ff9c[];
extern u8 data_0211ffb4[];
extern u8 data_0211ffcc[];
extern u8 data_0211ffe4[];
extern u8 data_0211fffc[];
extern u8 data_02120014[];
extern u8 data_0212002c[];
extern u8 data_02120044[];
extern u8 data_0212027c[];
extern u8 data_0212036c[];
extern u8 data_0212045c[];
extern u8 data_0212054c[];
extern u8 data_0212063c[];
extern u8 data_0212072c[];
extern u8 data_0212081c[];
extern u8 data_0212090c[];
extern u8 data_021209fc[];
extern u8 data_02120aec[];
extern u8 data_02120bdc[];
extern u8 data_02120ccc[];
extern u8 data_02120dbc[];
extern u8 data_02120eac[];
extern u8 data_02120f9c[];
extern u8 data_0212108c[];
extern u8 data_0212117c[];
extern u8 data_0212126c[];
extern u8 data_0212135c[];
extern u8 data_0212144c[];

const u32 gNpcVoiceSounds[1]    = {(u32) &data_02120014};
const u32 gNpcSocialVoices[284] = {(u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211ff84,
                                   (u32) &data_02120f9c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211feac,
                                   (u32) &data_0212108c, 0x02060101, 0x02020202, 0x00000202, (u32) &data_0211ff9c,
                                   (u32) &data_0212117c, 0x02080000, 0x02020202, 0x00000202, (u32) &data_0211ff3c,
                                   (u32) &data_0212045c, 0x02040301, 0x02020202, 0x00000202, (u32) &data_0211ffb4,
                                   (u32) &data_02120dbc, 0x02FF0300, 0x02020202, 0x00000202, (u32) &data_0211fffc,
                                   (u32) &data_02120eac, 0x02020700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02040100, 0x02020202, 0x00000202, (u32) &data_02120044,
                                   (u32) &data_0212072c, 0x02050700, 0x02020202, 0x00000202, (u32) &data_0211ffe4,
                                   (u32) &data_0212063c, 0x02090001, 0x02020202, 0x00000202, (u32) &data_0211ff9c,
                                   (u32) &data_0212117c, 0x02080400, 0x02020202, 0x00000202, (u32) &data_0211ffe4,
                                   (u32) &data_0212063c, 0x02070101, 0x02020202, 0x00000202, (u32) &data_0211fe94,
                                   (u32) &data_02120bdc, 0x02FF0000, 0x02020202, 0x00000202, (u32) &data_0211fe7c,
                                   (u32) &data_021209fc, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fef4,
                                   (u32) &data_02120aec, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211feac,
                                   (u32) &data_0212108c, 0x02050101, 0x02020202, 0x00000202, (u32) &data_0212002c,
                                   (u32) &data_0212144c, 0x02FF0400, 0x02020202, 0x00000202, (u32) &data_0211ffcc,
                                   (u32) &data_0212135c, 0x02030100, 0x02020202, 0x00000202, (u32) &data_0211fec4,
                                   (u32) &data_0212027c, 0x02040300, 0x02020202, 0x00000202, (u32) &data_0211fedc,
                                   (u32) &data_02120ccc, 0x02050000, 0x02020202, 0x00000202, (u32) &data_0211ff54,
                                   (u32) &data_0212054c, 0x02020701, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02060700, 0x02020202, 0x00000202, (u32) &data_0211ff6c,
                                   (u32) &data_0212126c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211ff9c,
                                   (u32) &data_0212117c, 0x020A0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fef4,
                                   (u32) &data_02120aec, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fef4,
                                   (u32) &data_02120aec, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fef4,
                                   (u32) &data_02120aec, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fef4,
                                   (u32) &data_02120aec, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fef4,
                                   (u32) &data_02120aec, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211feac,
                                   (u32) &data_0212108c, 0x02FF0701, 0x02020202, 0x00000202, (u32) &data_0211feac,
                                   (u32) &data_0212108c, 0x02FF0701, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211feac,
                                   (u32) &data_0212108c, 0x02FF0701, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_02120014,
                                   (u32) &data_0212036c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211ff24,
                                   (u32) &data_0212081c, 0x02FF0701, 0x02020202, 0x00000202, (u32) &data_0211ff24,
                                   (u32) &data_0212081c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211ff0c,
                                   (u32) &data_0212090c, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211ff84,
                                   (u32) &data_02120f9c, 0x02FF0700, 0x02020202, 0x00000202};
