/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 ArcadeArmada_Leave[];
extern u8 ArcadeArmada_Update[];
extern u8 ArcadeCross_Leave[];
extern u8 ArcadeCross_Update[];
extern u8 ArcadeCross_Enter[];
extern u8 ArcadeBustinOut_Leave[];
extern u8 ArcadeBustinOut_Update[];
extern u8 ArcadeBustinOut_Enter[];
extern u8 ArcadePool_Leave[];
extern u8 ArcadePool_Update[];
extern u8 ArcadePool_Enter[];
extern u8 ArcadeBaseball_Leave[];
extern u8 ArcadeBaseball_Update[];
extern u8 ArcadeBaseball_Enter[];
extern u8 ArcadePie_Leave[];
extern u8 ArcadePie_Update[];
extern u8 ArcadePie_Enter[];
extern u8 ArcadeBilliards_Leave[];
extern u8 ArcadeBilliards_Update[];
extern u8 ArcadeBilliards_Enter[];
extern u8 ArcadeCopter_Leave[];
extern u8 ArcadeCopter_Update[];
extern u8 ArcadeCopter_Enter[];
extern u8 ArcadeSisyphus_Leave[];
extern u8 ArcadeSisyphus_Update[];
extern u8 ArcadeSisyphus_Enter[];
extern u8 ArcadeMaze_Leave[];
extern u8 ArcadeMaze_Update[];
extern u8 ArcadeMaze_Enter[];

const u32 data_0211e204[1]  = {(u32) &ArcadeArmada_Update};
const u32 data_0211e208[28] = {
    (u32) &ArcadeArmada_Leave,     (u32) &ArcadeBaseball_Enter,  (u32) &ArcadeBaseball_Update, (u32) &ArcadeBaseball_Leave,
    (u32) &ArcadeMaze_Enter,       (u32) &ArcadeMaze_Update,     (u32) &ArcadeMaze_Leave,      (u32) &ArcadeBustinOut_Enter,
    (u32) &ArcadeBustinOut_Update, (u32) &ArcadeBustinOut_Leave, (u32) &ArcadeCopter_Enter,    (u32) &ArcadeCopter_Update,
    (u32) &ArcadeCopter_Leave,     (u32) &ArcadeSisyphus_Enter,  (u32) &ArcadeSisyphus_Update, (u32) &ArcadeSisyphus_Leave,
    (u32) &ArcadePie_Enter,        (u32) &ArcadePie_Update,      (u32) &ArcadePie_Leave,       (u32) &ArcadeBilliards_Enter,
    (u32) &ArcadeBilliards_Update, (u32) &ArcadeBilliards_Leave, (u32) &ArcadePool_Enter,      (u32) &ArcadePool_Update,
    (u32) &ArcadePool_Leave,       (u32) &ArcadeCross_Enter,     (u32) &ArcadeCross_Update,    (u32) &ArcadeCross_Leave};
