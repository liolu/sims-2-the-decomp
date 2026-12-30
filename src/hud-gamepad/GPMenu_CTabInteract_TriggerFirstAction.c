/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetResource(void *, M2C_UNK *);
s32 CControllerManager_GetTopType(s32);
M2C_UNK GPMenu_CTabInteract_HandleActionResult(void *, s32, u16);
M2C_UNK Sound_Play(s32);
extern M2C_UNK data_0211f8e0;
extern GameWorld *gWorld;

/* Simulates a click on the first action button: calls DoAction(0) of the target and handles the result, if the
 * player is available. */
void GPMenu_CTabInteract_TriggerFirstAction(GPMenu_CTabInteract *self) {
    s32 topType;
    u16 actionIndex;
    void **interactable;
    void *button;
    void *tab;

    button = self->actionButtons;
    if (M2C_FIELD(button, volatile u8 *, 0x95) != 0) {
        M2C_FIELD(button, volatile u8 *, 0x95)  = 0U;
        M2C_FIELD(button, volatile s32 *, 0x14) = (s32) ((M2C_FIELD(button, volatile s32 *, 0x14) & ~0xF000) | 0x1000);
        CActorSprite_SetResource(button, &data_0211f8e0);
    }
    M2C_FIELD(button, volatile s32 *, 0x88) = 0;
    actionIndex                             = M2C_FIELD(button, volatile u16 *, 0xA);
    tab                                     = M2C_FIELD(button, void **, 0x90);
    topType                                 = CControllerManager_GetTopType(M2C_FIELD(gWorld, volatile s32 *, 0xF8) + 0xE0);
    if (topType == 3) {
        return;
    }
    if (topType == 0x10) {
        return;
    }
    Sound_Play(0x159);
    interactable = M2C_FIELD(*M2C_FIELD(tab, void ***, 0x300), void ***, 0x130);
    GPMenu_CTabInteract_HandleActionResult(
        tab, M2C_FIELD(*interactable, s32(**)(void **, u16), 0x14)(interactable, actionIndex), actionIndex);
}
