/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
struct V {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
};
struct L {
    V *a;
    V *b;
};
struct S {
    u8 pad0[0x44];
    V *a[5];
    V *b;
    V *c[4];
    V *d[4];
};

extern "C" {
void State_SetInputLock(...);
void Bg_SetScroll(...);
void Bg_HideLayer(...);
void *CListManager_GetHead(...);
void Mem_Delete(...);
extern GameWorld *gWorld;

/* Closes the Interact tab: destroys sprites and targets, hides layer 3 and gives control back to the player if it
 * was locked. */
void GPMenu_CTabInteract_Close(void *self) {
    S *s;
    s32 i;
    s32 j;
    L *node;
    V *child;
    V *icon;
    s32 zero;

    s = (S *) self;
    for (i = 0; i < 5; i++) {
        child = s->a[i];
        if (child != NULL) {
            child->f1();
        }
    }
    child = s->b;
    if (child != NULL) {
        child->f1();
    }
    for (j = 0; j < 4; j++) {
        child = s->c[j];
        if (child != NULL) {
            child->f1();
        }
        child = s->d[j];
        if (child != NULL) {
            child->f1();
        }
    }
    node = (L *) CListManager_GetHead((u8 *) self + 0x298);
    while (node != NULL) {
        u8 *item = *(u8 **) node;
        if (item != NULL) {
            icon = *(V **) (item + 0x10);
            if (icon != NULL) {
                if (icon != NULL) {
                    icon->f1();
                }
            }
            Mem_Delete(item);
        }
        node = *(L **) ((u8 *) node + 4);
    }
    Bg_SetScroll(3, 0, 0);
    Bg_HideLayer(3);
    if (((GPMenu_CTabInteract *) self)->isInputLocked != 0) {
        if ((s32) gWorld->player != 0) {
            ((GPMenu_CTabInteract *) self)->isInputLocked = (zero = 0);
            State_SetInputLock((s32) gWorld->player, ((GPMenu_CTabInteract *) self)->isInputLocked, zero);
        }
    }
    ((V *) ((u8 *) self + 0x298))->f7();
}
}
