/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CPirateCards_StateDrawOne[];
extern u8 CPirateCards_StateDeal[];
extern u8 CPirateCards_StateSwitchPlayers[];
extern u8 CPirateCards_StateTreasureCard[];
extern u8 CPirateCards_StateDrawTwo[];
extern u8 CPirateCards_StateFireCannon[];
extern u8 CPirateCards_StateWalkPlank[];
extern u8 CPirateCards_StateDiscard[];
extern u8 CPirateCards_StatePlay[];
extern u8 CPirateCards_StateDraw[];

const u32 gPirateStates[10] = {(u32) &CPirateCards_StateDraw,          (u32) &CPirateCards_StatePlay,
                               (u32) &CPirateCards_StateDiscard,       (u32) &CPirateCards_StateWalkPlank,
                               (u32) &CPirateCards_StateFireCannon,    (u32) &CPirateCards_StateDrawTwo,
                               (u32) &CPirateCards_StateSwitchPlayers, (u32) &CPirateCards_StateDeal,
                               (u32) &CPirateCards_StateDrawOne,       (u32) &CPirateCards_StateTreasureCard};
const u32 data_02117230[32] = {0x19411940, 0x00021942, 0x19441943, 0x00021945, 0x19511950, 0x00021952, 0x199E199D, 0x0002199F,
                               0x19A119A0, 0x000219A2, 0x19BC19BB, 0x000219BD, 0x19D319D2, 0x000219D4, 0x19BF19BE, 0x000219C0,
                               0x19A419A3, 0x000219A5, 0x19A719A6, 0x000219A8, 0x19AA19A9, 0x000219AB, 0x19AD19AC, 0x000219AE,
                               0x19B019AF, 0x000219B1, 0x19B319B2, 0x000219B4, 0x19B919B8, 0x000219BA, 0x19B619B5, 0x000219B7};
const u32 data_021172b0[38] = {0x19541953, 0x0000FFFF, 0x195A1959, 0x0000FFFF, 0x19631962, 0x0000FFFF, 0x196C196B, 0x0000FFFF,
                               0x19721971, 0x0000FFFF, 0x19781977, 0x0000FFFF, 0x198A1989, 0x0000FFFF, 0x197E197D, 0x0000FFFF,
                               0x19871986, 0x0000FFFF, 0x19571956, 0x00001958, 0x195D195C, 0x00001958, 0x19661965, 0x00001958,
                               0x196F196E, 0x00001958, 0x19751974, 0x00001958, 0x197B197A, 0x00001958, 0x198D198C, 0x00001958,
                               0x19811980, 0x00001958, 0x1960195F, 0x0000FFFF, 0x19841983, 0x0000FFFF};
