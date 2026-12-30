#include "m2c.h"
extern u8 CPirateCards_PlankStageSplash[];
extern u8 CPirateCards_PlankStageFall[];
extern u8 CPirateCards_PlankStageWalk[];
extern u8 CPirateCards_PlankStagePuff[];
extern u8 CPirateCards_PlankStageCards[];
const u32 gPiratePlankStages[5] = {(u32) &CPirateCards_PlankStageCards, (u32) &CPirateCards_PlankStagePuff,
                                   (u32) &CPirateCards_PlankStageWalk, (u32) &CPirateCards_PlankStageFall,
                                   (u32) &CPirateCards_PlankStageSplash};
