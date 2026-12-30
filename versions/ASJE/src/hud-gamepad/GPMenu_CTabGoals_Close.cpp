/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
#include "nds_regs.h"
struct VA {
    virtual void f0();
    virtual void f1();
};
typedef struct {
    u16 v;
} S16;

extern "C" M2C_UNK RomBin_Unload(s32);
extern "C" M2C_UNK Bg_SetScroll(s32, s32, s32);
extern "C" M2C_UNK Bg_HideLayer(s32);
extern "C" M2C_UNK Bg_SetPriority(s32, s32);
extern "C" u16 Bg_GetControl(s32);
extern "C" M2C_UNK Text_SetLayer(S16);

/* Closes the Goals tab: destroys texts, icon, arrows and touch area, frees file 0xE4D and restores layers 1 and 3. */
extern "C" void GPMenu_CTabGoals_Close(GPMenu_CTabGoals *self) {
    void *child;
    S16 layerControl;

    RomBin_Unload(0xE4D);
    child = self->titleText;
    if (child != NULL) {
        ((VA *) child)->f1();
    }
    child = self->iconSprite;
    if (child != NULL) {
        ((VA *) child)->f1();
    }
    child = (void *) self->upArrow;
    if (child != NULL) {
        ((VA *) child)->f1();
    }
    child = (void *) self->downArrow;
    if (child != NULL) {
        ((VA *) child)->f1();
    }
    child = self->listTouchArea;
    if (child != NULL) {
        ((VA *) child)->f1();
    }
    child = (void *) self->scoreMessageText;
    if (child != NULL) {
        if (child != NULL) {
            ((VA *) child)->f1();
        }
    }
    child = (void *) self->scoreValueText;
    if (child != NULL) {
        if (child != NULL) {
            ((VA *) child)->f1();
        }
    }
    Bg_SetScroll(3, 0, 0);
    Bg_HideLayer(3);
    Bg_SetScroll(1, 0, 0);
    Bg_SetPriority(1, self->savedPriority & 0xFF);
    layerControl.v = Bg_GetControl(1);
    Text_SetLayer(layerControl);
    *(volatile u32 *) REG_DISPCNT_SUB = *(volatile u32 *) REG_DISPCNT_SUB & ~0x2000;
}
