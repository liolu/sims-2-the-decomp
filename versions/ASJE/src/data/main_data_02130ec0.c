/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CLotteryTicketController_Dtor[];
extern u8 CLotteryTicketController_DeletingDtor[];
extern u8 CLotteryTicketController_GetParams[];
extern u8 CLotteryTicketController_OnMessage[];
extern u8 CLotteryTicketController_Update[];
extern u8 CLotteryTicketController_SetParams[];

u32 CLotteryTicketController_vtable[8] = {(u32) &CLotteryTicketController_Dtor,
                                          (u32) &CLotteryTicketController_DeletingDtor,
                                          (u32) &CLotteryTicketController_Update,
                                          (u32) &CLotteryTicketController_SetParams,
                                          (u32) &CLotteryTicketController_GetParams,
                                          (u32) &CController_OnDeactivate,
                                          (u32) &CController_OnActivate,
                                          (u32) &CLotteryTicketController_OnMessage};
