/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CMusicKeyboardController_Dtor[];
extern u8 CMusicKeyboardController_DeletingDtor[];
extern u8 CMusicKeyboardController_GetParams[];
extern u8 CMusicKeyboardController_OnMessage[];
extern u8 CMusicKeyboardController_Update[];
extern u8 CMusicKeyboardController_SetParams[];

u32 CMusicKeyboardController_vtable[8] = {(u32) &CMusicKeyboardController_Dtor,
                                          (u32) &CMusicKeyboardController_DeletingDtor,
                                          (u32) &CMusicKeyboardController_Update,
                                          (u32) &CMusicKeyboardController_SetParams,
                                          (u32) &CMusicKeyboardController_GetParams,
                                          (u32) &CController_OnDeactivate,
                                          (u32) &CController_OnActivate,
                                          (u32) &CMusicKeyboardController_OnMessage};
