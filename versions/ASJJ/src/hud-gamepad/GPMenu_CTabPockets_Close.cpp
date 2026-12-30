/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VB {
    virtual void f0();
    virtual void f1();
};

extern "C" void Bg_HideLayer(s32);

/* Closes the Pockets tab: destroys items, icons, counters, tools and buttons, then hides layer 3. */
extern "C" void GPMenu_CTabPockets_Close(void *self) {
    s32 i;
    void *child;
    void **fields;

    fields = (void **) self;
    i      = 3;
    do {
        child = fields[0x2B + i];
        if (child != NULL) {
            ((VB *) child)->f1();
        }
        child = fields[0x27 + i];
        if (child != NULL) {
            ((VB *) child)->f1();
        }
        i -= 1;
    } while (i >= 0);
    i = 0;
    if (((GPMenu_CTabPockets *) self)->itemCount > 0) {
        do {
            child = fields[0x10 + i];
            if (child != NULL) {
                ((VB *) child)->f1();
            }
            i += 1;
        } while (i < ((GPMenu_CTabPockets *) self)->itemCount);
    }
    i = 0;
    do {
        child = fields[6 + i];
        if (child != NULL) {
            ((VB *) child)->f1();
        }
        i += 1;
    } while (i < 6);
    i = 0;
    do {
        child = fields[12 + i];
        if (child != NULL) {
            ((VB *) child)->f1();
        }
        i += 1;
    } while (i < 4);
    i = 0;
    do {
        child = fields[0x35 + i];
        if (child != NULL) {
            ((VB *) child)->f1();
        }
        i += 1;
    } while (i < 3);
    Bg_HideLayer(3);
}
