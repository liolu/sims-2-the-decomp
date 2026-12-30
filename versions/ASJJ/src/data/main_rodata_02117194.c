/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CPirateCards_CannonStageExplode[];
extern u8 CPirateCards_CannonStageFly[];

const u32 data_02117194[1]       = {0x0000193D};
const u32 gPirateCannonStages[2] = {(u32) &CPirateCards_CannonStageFly, (u32) &CPirateCards_CannonStageExplode};
