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
};

extern "C" void Bg_HideLayer(s32 a);
extern "C" void Bg_SetScroll(s32 a, s32 b, s32 c);
extern "C" void Screen_ClearDisplayBits(s32 a);
extern "C" void ActorList_DestroyAll(void *arg0);
extern "C" void Bg_ResetAllLayers(void);
extern "C" s32 gScreen;
extern "C" u8 gActorLists[];

/* Closes menu 12: closes the current tab, destroys the 5 tabs, their buttons and all actors of the screen, and
 * resets the layers. */
extern "C" void GPMenu_CCore_Stop(u8 *self) {
    s32 i;

    if (((GPMenu_CCore *) self)->menuState != 2) {
        ((VA **) &((GPMenu_CCore *) self)->interactTab)[((GPMenu_CCore *) self)->currentTab]->f6();
    }
    i = 0;
    do {
        ((VA **) &((GPMenu_CCore *) self)->interactTab)[i]->f3();
        if (((VA **) &((GPMenu_CCore *) self)->interactTab)[i] != 0) {
            ((VA **) &((GPMenu_CCore *) self)->interactTab)[i]->f1();
        }
        if (((VA **) (self + 0x48))[i] != 0) {
            ((VA **) (self + 0x48))[i]->f1();
        }
        i++;
    } while (i < 5);
    Bg_HideLayer(3);
    Bg_HideLayer(0);
    Bg_SetScroll(3, 0, 0);
    Bg_SetScroll(0, 0, 0);
    Screen_ClearDisplayBits(0xE000);
    ActorList_DestroyAll((u8 *) gActorLists + gScreen * 0x34);
    Bg_ResetAllLayers();
}
