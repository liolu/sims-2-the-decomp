/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 texmtxCalc_3dsMax_flagTRS_[];
extern u8 texmtxCalc_3dsMax_flagTR_[];
extern u8 texmtxCalc_3dsMax_flagTS_[];
extern u8 texmtxCalc_3dsMax_flagT_[];
extern u8 texmtxCalc_3dsMax_flagRS_[];
extern u8 texmtxCalc_3dsMax_flagR_[];
extern u8 texmtxCalc_3dsMax_flagS_[];
extern u8 texmtxCalc_3dsMax_flag_[];

u32 gTexMtx3dsMaxFuncs[8] = {(u32) &texmtxCalc_3dsMax_flag_,   (u32) &texmtxCalc_3dsMax_flagS_,
                             (u32) &texmtxCalc_3dsMax_flagR_,  (u32) &texmtxCalc_3dsMax_flagRS_,
                             (u32) &texmtxCalc_3dsMax_flagT_,  (u32) &texmtxCalc_3dsMax_flagTS_,
                             (u32) &texmtxCalc_3dsMax_flagTR_, (u32) &texmtxCalc_3dsMax_flagTRS_};
