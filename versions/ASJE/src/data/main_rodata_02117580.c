/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CPirateCards_PlayWireless[];
extern u8 CPirateCards_PlayHotSeat[];
extern u8 CPirateCards_PlayAi[];

const u32 gPiratePlayFuncs[3] = {(u32) &CPirateCards_PlayAi, (u32) &CPirateCards_PlayHotSeat,
                                 (u32) &CPirateCards_PlayWireless};
