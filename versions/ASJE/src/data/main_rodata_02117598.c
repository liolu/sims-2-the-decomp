/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CPirateCards_DrawWireless[];
extern u8 CPirateCards_DrawHotSeat[];
extern u8 CPirateCards_DrawAi[];
extern u8 CPirateCards_PlankStageSplash[];
extern u8 CPirateCards_PlankStageFall[];
extern u8 CPirateCards_PlankStageWalk[];
extern u8 CPirateCards_PlankStagePuff[];
extern u8 CPirateCards_PlankStageCards[];

const u32 gPirateDrawFuncs[3]    = {(u32) &CPirateCards_DrawAi, (u32) &CPirateCards_DrawHotSeat,
                                    (u32) &CPirateCards_DrawWireless};
const u32 gPiratePlankStages[5]  = {(u32) &CPirateCards_PlankStageCards, (u32) &CPirateCards_PlankStagePuff,
                                    (u32) &CPirateCards_PlankStageWalk, (u32) &CPirateCards_PlankStageFall,
                                    (u32) &CPirateCards_PlankStageSplash};
const u32 gPirateStatusTexts[10] = {0x00000689, 0x0000068A, 0x0000068B, 0x0000068C, 0x0000068D,
                                    0x0000068E, 0x0000068F, 0x00000690, 0x00000691, 0x00000692};
