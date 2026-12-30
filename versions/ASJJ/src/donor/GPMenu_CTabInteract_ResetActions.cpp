/* compiler: 1.2/sp2p3  */
#include "classes.h"
/* func_0206a288 from sims-2-the/src/auto/func_0206a288.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual s32 f4(s32 a);
};
extern "C" {
extern void Text_ClearMapRow(s32, s32, s32);
extern s32 data_0213df90[];

/* Clears the action texts and buttons, then reads again the number of actions of the target and whether each one
 * is allowed (+0x94 of the button). */
void GPMenu_CTabInteract_ResetActions(void *self) {
    u8 *tabBytes;
    s32 i;
    s32 column;
    s32 row;
    s32 count;
    u8 *target;
    u8 *interactable;
    s32 *positions;

    tabBytes = (u8 *) self;
    i        = 0;
    do {
        positions = data_0213df90;
        column    = (((positions[i * 2] >> 12)) - 0x66) >> 3;
        row       = ((positions[i * 2 + 1] >> 12) + 0x10) >> 3;
        Text_ClearMapRow(column, row, column + 0xA);
        Text_ClearMapRow(column, row + 1, column + 0xA);
        i += 1;
    } while (i < 4);

    target = (u8 *) ((GPMenu_CTabInteract *) tabBytes)->currentTarget;
    if (target == 0 || (interactable = *(u8 **) (*(u8 **) target + 0x130)) == 0 || *(s32 *) (target + 4) == 2) {
        i = 0;
        do {
            *(s32 *) (((u8 **) (tabBytes + 0x5C))[i] + 4) &= ~1;
            *(s32 *) (((u8 **) &((GPMenu_CTabInteract *) tabBytes)->actionButtons)[i] + 4) &= ~1;
            i += 1;
        } while (i < 4);
        ((GPMenu_CTabInteract *) tabBytes)->actionCount      = 0;
        ((GPMenu_CTabInteract *) tabBytes)->slideTimer       = 0;
        ((GPMenu_CTabInteract *) tabBytes)->hasAllowedAction = 0;
        return;
    }
    ((GPMenu_CTabInteract *) tabBytes)->actionCount      = *(s32 *) (interactable + 8);
    ((GPMenu_CTabInteract *) tabBytes)->hasAllowedAction = 0;
    count                                                = ((GPMenu_CTabInteract *) tabBytes)->actionCount;
    i                                                    = 0;
    if (count > 0) {
        do {
            *(s32 *) (((u8 **) (tabBytes + 0x5C))[i] + 4) &= ~1;
            *(s32 *) (((u8 **) &((GPMenu_CTabInteract *) tabBytes)->actionButtons)[i] + 4) &= ~1;
            if (((VA *) *(u8 **) (*(u8 **) (u8 *) ((GPMenu_CTabInteract *) tabBytes)->currentTarget + 0x130))->f4(i) != 0) {
                *(u8 *) (((u8 **) &((GPMenu_CTabInteract *) tabBytes)->actionButtons)[i] + 0x94) = 0;
                ((GPMenu_CTabInteract *) tabBytes)->hasAllowedAction                             = 1;
            } else {
                *(u8 *) (((u8 **) &((GPMenu_CTabInteract *) tabBytes)->actionButtons)[i] + 0x94) = 1;
            }
            i += 1;
        } while (i < ((GPMenu_CTabInteract *) tabBytes)->actionCount);
    }
    i = ((GPMenu_CTabInteract *) tabBytes)->actionCount;
    if (i < 4) {
        do {
            *(s32 *) (((u8 **) (tabBytes + 0x5C))[i] + 4) &= ~1;
            *(s32 *) (((u8 **) &((GPMenu_CTabInteract *) tabBytes)->actionButtons)[i] + 4) &= ~1;
            *(u8 *) (((u8 **) &((GPMenu_CTabInteract *) tabBytes)->actionButtons)[i] + 0x94) = 1;
            i += 1;
        } while (i < 4);
    }
    ((GPMenu_CTabInteract *) tabBytes)->slideTimer = 6;
}
}
