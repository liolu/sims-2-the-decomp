/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 texmtxCalc_flagTRS_[];
extern u8 texmtxCalc_flagTR_[];
extern u8 texmtxCalc_flagTS_[];
extern u8 texmtxCalc_flagT_[];
extern u8 texmtxCalc_flagRS_[];
extern u8 texmtxCalc_flagR_[];
extern u8 texmtxCalc_flagS_[];
extern u8 texmtxCalc_flag_[];

u32 gTexMtxMayaFuncs[8] = {(u32) &texmtxCalc_flag_,   (u32) &texmtxCalc_flagS_,  (u32) &texmtxCalc_flagR_,
                           (u32) &texmtxCalc_flagRS_, (u32) &texmtxCalc_flagT_,  (u32) &texmtxCalc_flagTS_,
                           (u32) &texmtxCalc_flagTR_, (u32) &texmtxCalc_flagTRS_};
