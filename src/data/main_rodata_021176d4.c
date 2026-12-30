/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CPirateCards_DrawWireless[];
extern u8 CPirateCards_DrawHotSeat[];
extern u8 CPirateCards_DrawAi[];

const u32 gPirateDrawFuncs[3] = {(u32) &CPirateCards_DrawAi, (u32) &CPirateCards_DrawHotSeat,
                                 (u32) &CPirateCards_DrawWireless};
