/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 texmtxCalc_Xsi_flagTRS_[];
extern u8 texmtxCalc_Xsi_flagTR_[];
extern u8 texmtxCalc_Xsi_flagTS_[];
extern u8 texmtxCalc_Xsi_flagT_[];
extern u8 texmtxCalc_Xsi_flagRS_[];
extern u8 texmtxCalc_Xsi_flagR_[];
extern u8 texmtxCalc_Xsi_flagS_[];
extern u8 texmtxCalc_Xsi_flag_[];

u32 gTexMtxXsiFuncs[8] = {(u32) &texmtxCalc_Xsi_flag_,   (u32) &texmtxCalc_Xsi_flagS_,  (u32) &texmtxCalc_Xsi_flagR_,
                          (u32) &texmtxCalc_Xsi_flagRS_, (u32) &texmtxCalc_Xsi_flagT_,  (u32) &texmtxCalc_Xsi_flagTS_,
                          (u32) &texmtxCalc_Xsi_flagTR_, (u32) &texmtxCalc_Xsi_flagTRS_};
