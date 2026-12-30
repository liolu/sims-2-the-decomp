/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CStatPanelController_Dtor[];
extern u8 CStatPanelController_DeletingDtor[];
extern u8 CStatPanelController_GetParams[];
extern u8 CStatPanelController_OnMessage[];
extern u8 CStatPanelController_Update[];
extern u8 CStatPanelController_SetParams[];

u32 CStatPanelController_vtable[8] = {(u32) &CStatPanelController_Dtor,      (u32) &CStatPanelController_DeletingDtor,
                                      (u32) &CStatPanelController_Update,    (u32) &CStatPanelController_SetParams,
                                      (u32) &CStatPanelController_GetParams, (u32) &CController_OnDeactivate,
                                      (u32) &CController_OnActivate,         (u32) &CStatPanelController_OnMessage};
