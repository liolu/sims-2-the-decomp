/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02136a14[];
extern u8 CTradingGame_Dtor[];
extern u8 CTradingGame_DeletingDtor[];
extern u8 CTradingGame_OnPopupResult[];
extern u8 CTradingGame_Stop[];
extern u8 CTradingGame_Update[];
extern u8 CTradingGame_Start[];

u32 CTradingGame_vtable[8] = {(u32) &CTradingGame_Dtor,
                              (u32) &CTradingGame_DeletingDtor,
                              (u32) &CTradingGame_Start,
                              (u32) &CTradingGame_Update,
                              (u32) &CTradingGame_Stop,
                              (u32) &CTradingGame_OnPopupResult,
                              0xFFFFFFDC,
                              (u32) &data_02136a14};
