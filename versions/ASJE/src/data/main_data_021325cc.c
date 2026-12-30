/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CHBlankHeatWave_OnVBlank[];
extern u8 CHBlankHeatWave_UpdateTable[];
extern u8 CHBlankHeatWave_DeletingDtor[];
extern u8 CHBlankHeatWave_Dtor[];

u32 CHBlankHeatWave_vtable[4] = {(u32) &CHBlankHeatWave_Dtor, (u32) &CHBlankHeatWave_DeletingDtor,
                                 (u32) &CHBlankHeatWave_OnVBlank, (u32) &CHBlankHeatWave_UpdateTable};
