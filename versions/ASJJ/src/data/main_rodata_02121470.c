/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0211fae4[];
extern u8 data_0211fafc[];
extern u8 data_0211fb14[];
extern u8 data_0211fb2c[];
extern u8 data_0211fb44[];
extern u8 data_0211fb5c[];
extern u8 data_0211fb74[];
extern u8 data_0211fb8c[];
extern u8 data_0211fba4[];
extern u8 data_0211fbbc[];
extern u8 data_0211fbd4[];
extern u8 data_0211fbec[];
extern u8 data_0211fc04[];
extern u8 data_0211fc1c[];
extern u8 data_0211fc34[];
extern u8 data_0211fc4c[];
extern u8 data_0211fc64[];
extern u8 data_0211fc7c[];
extern u8 data_0211fc94[];
extern u8 data_0211fcac[];
extern u8 data_0211fee4[];
extern u8 data_0211ffd4[];
extern u8 data_021200c4[];
extern u8 data_021201b4[];
extern u8 data_021202a4[];
extern u8 data_02120394[];
extern u8 data_02120484[];
extern u8 data_02120574[];
extern u8 data_02120664[];
extern u8 data_02120754[];
extern u8 data_02120844[];
extern u8 data_02120934[];
extern u8 data_02120a24[];
extern u8 data_02120b14[];
extern u8 data_02120c04[];
extern u8 data_02120cf4[];
extern u8 data_02120de4[];
extern u8 data_02120ed4[];
extern u8 data_02120fc4[];
extern u8 data_021210b4[];

const u32 gNpcVoiceSounds[1]    = {(u32) &data_0211fc7c};
const u32 gNpcSocialVoices[284] = {(u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fbec,
                                   (u32) &data_02120c04, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fb14,
                                   (u32) &data_02120cf4, 0x02060101, 0x02020202, 0x00000202, (u32) &data_0211fc04,
                                   (u32) &data_02120de4, 0x02080000, 0x02020202, 0x00000202, (u32) &data_0211fba4,
                                   (u32) &data_021200c4, 0x02040301, 0x02020202, 0x00000202, (u32) &data_0211fc1c,
                                   (u32) &data_02120a24, 0x02FF0300, 0x02020202, 0x00000202, (u32) &data_0211fc64,
                                   (u32) &data_02120b14, 0x02020700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02040100, 0x02020202, 0x00000202, (u32) &data_0211fcac,
                                   (u32) &data_02120394, 0x02050700, 0x02020202, 0x00000202, (u32) &data_0211fc4c,
                                   (u32) &data_021202a4, 0x02090001, 0x02020202, 0x00000202, (u32) &data_0211fc04,
                                   (u32) &data_02120de4, 0x02080400, 0x02020202, 0x00000202, (u32) &data_0211fc4c,
                                   (u32) &data_021202a4, 0x02070101, 0x02020202, 0x00000202, (u32) &data_0211fafc,
                                   (u32) &data_02120844, 0x02FF0000, 0x02020202, 0x00000202, (u32) &data_0211fae4,
                                   (u32) &data_02120664, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fb5c,
                                   (u32) &data_02120754, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fb14,
                                   (u32) &data_02120cf4, 0x02050101, 0x02020202, 0x00000202, (u32) &data_0211fc94,
                                   (u32) &data_021210b4, 0x02FF0400, 0x02020202, 0x00000202, (u32) &data_0211fc34,
                                   (u32) &data_02120fc4, 0x02030100, 0x02020202, 0x00000202, (u32) &data_0211fb2c,
                                   (u32) &data_0211fee4, 0x02040300, 0x02020202, 0x00000202, (u32) &data_0211fb44,
                                   (u32) &data_02120934, 0x02050000, 0x02020202, 0x00000202, (u32) &data_0211fbbc,
                                   (u32) &data_021201b4, 0x02020701, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02060700, 0x02020202, 0x00000202, (u32) &data_0211fbd4,
                                   (u32) &data_02120ed4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc04,
                                   (u32) &data_02120de4, 0x020A0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fb5c,
                                   (u32) &data_02120754, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fb5c,
                                   (u32) &data_02120754, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fb5c,
                                   (u32) &data_02120754, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fb5c,
                                   (u32) &data_02120754, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fb5c,
                                   (u32) &data_02120754, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fb14,
                                   (u32) &data_02120cf4, 0x02FF0701, 0x02020202, 0x00000202, (u32) &data_0211fb14,
                                   (u32) &data_02120cf4, 0x02FF0701, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fb14,
                                   (u32) &data_02120cf4, 0x02FF0701, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fc7c,
                                   (u32) &data_0211ffd4, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fb8c,
                                   (u32) &data_02120484, 0x02FF0701, 0x02020202, 0x00000202, (u32) &data_0211fb8c,
                                   (u32) &data_02120484, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fb74,
                                   (u32) &data_02120574, 0x02FF0700, 0x02020202, 0x00000202, (u32) &data_0211fbec,
                                   (u32) &data_02120c04, 0x02FF0700, 0x02020202, 0x00000202};
