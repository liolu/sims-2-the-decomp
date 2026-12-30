/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CWeatherController_Dtor[];
extern u8 CWeatherController_DeletingDtor[];
extern u8 CWeatherController_GetParams[];
extern u8 CWeatherController_Update[];
extern u8 CWeatherController_SetParams[];

u32 CWeatherController_vtable[8] = {(u32) &CWeatherController_Dtor,      (u32) &CWeatherController_DeletingDtor,
                                    (u32) &CWeatherController_Update,    (u32) &CWeatherController_SetParams,
                                    (u32) &CWeatherController_GetParams, (u32) &CController_OnDeactivate,
                                    (u32) &CController_OnActivate,       (u32) &CController_OnMessage};
