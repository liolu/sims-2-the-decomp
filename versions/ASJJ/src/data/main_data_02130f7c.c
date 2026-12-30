/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CBasePlayerController_Dtor[];
extern u8 CBasePlayerController_DeletingDtor[];
extern u8 CBasePlayerController_GetParams[];
extern u8 CBasePlayerController_OnMessage[];
extern u8 CBasePlayerController_Update[];
extern u8 CBasePlayerController_SetParams[];

u32 CBasePlayerController_vtable[8] = {(u32) &CBasePlayerController_Dtor,      (u32) &CBasePlayerController_DeletingDtor,
                                       (u32) &CBasePlayerController_Update,    (u32) &CBasePlayerController_SetParams,
                                       (u32) &CBasePlayerController_GetParams, (u32) &CController_OnDeactivate,
                                       (u32) &CController_OnActivate,          (u32) &CBasePlayerController_OnMessage};
