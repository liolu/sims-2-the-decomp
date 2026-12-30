/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CPirateCards_DiscardWireless[];
extern u8 CPirateCards_DiscardHotSeat[];
extern u8 CPirateCards_DiscardAi[];

const u32 gPirateDiscardFuncs[3] = {(u32) &CPirateCards_DiscardAi, (u32) &CPirateCards_DiscardHotSeat,
                                    (u32) &CPirateCards_DiscardWireless};
