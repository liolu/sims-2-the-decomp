/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(u8 a);
};
struct V3 {
    s32 x;
    s32 y;
    s32 z;
};
struct V2 {
    s32 x;
    s32 y;
};
struct One {
    s32 v;
};

extern "C" void *Mem_New(s32, s32, s32);
extern "C" M2C_UNK IActorStylus_Ctor(void *, s32);
extern "C" void IActorStylus_SetRegionCircle(void *, One);
extern "C" u8 data_ov001_0214b1a4[];
extern "C" u8 CActorStylusPushbutton_vtable[];

/* Destroys the five +0x24 buttons then creates those of page page (0 list, 1 confirmation) from table
 * data_ov001_0214b1a4. */
extern "C" void CBuildMenu_CreateButtons(u8 *self, s32 page) {
    u8 *pageTable;
    s32 i;
    u8 *button;
    u8 *recordData;
    u8 *record;
    s32 y;
    u8 *oldButton;
    s32 j;
    volatile s32 scratch[5];
    s32 x;

    pageTable = ((u8 **) data_ov001_0214b1a4)[page];
    j         = 0;
    do {
        oldButton = ((u8 **) (self + 0x24))[j];
        if (oldButton != NULL) {
            if (oldButton != NULL) {
                ((VA *) oldButton)->f1();
            }
            ((u8 **) (self + 0x24))[j] = 0;
        }
        j++;
    } while (j < 5);
    i = 0;
    if ((s32) *pageTable <= 0) {
        return;
    }
    record     = pageTable;
    recordData = pageTable + 4;
    do {
        if (page == 0) {
            if ((u32) i >= (u32) (((CBuildMenu *) self)->roomCount + 2)) {
                goto next;
            }
        }
        button = (u8 *) Mem_New(0xA0, 0, 4);
        if (button != NULL) {
            IActorStylus_Ctor(button, 0);
            *(u8 **) button          = CActorStylusPushbutton_vtable;
            *(u8 **) (button + 0x90) = recordData;
            *(s32 *) (button + 0x94) = 0;
            *(s32 *) (button + 0x98) = 0;
            *(u8 *) (button + 0x9C)  = 1;
            *(u8 *) (button + 0x9D)  = 0;
            ((VA *) button)->f9(*(u8 *) (button + 0x9D));
        }
        ((u8 **) (self + 0x24))[i]                   = button;
        x                                            = record[2] << 12;
        scratch[0]                                   = x;
        scratch[3]                                   = x;
        *(s32 *) (((u8 **) (self + 0x24))[i] + 0x50) = x;
        y                                            = record[3] << 12;
        scratch[1]                                   = y;
        scratch[4]                                   = y;
        *(s32 *) (((u8 **) (self + 0x24))[i] + 0x54) = y;
        scratch[2]                                   = 0x10000;
        IActorStylus_SetRegionCircle(((u8 **) (self + 0x24))[i], *(One *) (s32 *) &scratch[2]);
    next:
        recordData += 0x12;
        record += 0x12;
        i++;
    } while (i < *pageTable);
}
