/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CTitleSceenMenu_ClearSelection[];
extern u8 CTitleSceenMenu_UpdateButtons[];
extern u8 CTitleSceenMenu_FadeInButtons[];
extern u8 CTitleSceenMenu_CreateButtons[];
extern u8 CTitleSceenMenu_WaitForTouch[];

const u32 gTitleStates[5] = {(u32) &CTitleSceenMenu_WaitForTouch, (u32) &CTitleSceenMenu_CreateButtons,
                             (u32) &CTitleSceenMenu_FadeInButtons, (u32) &CTitleSceenMenu_UpdateButtons,
                             (u32) &CTitleSceenMenu_ClearSelection};
