/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

extern "C" void Bg_ResetAllLayers(void *arg0);
extern "C" void ActorList_DestroyAll(void *arg0);
extern "C" s32 gScreen;
extern "C" u8 gActorLists[];

/* Closes the options menu: closes the open page, destroys the 4 pages (+0x2C) and the 4 buttons (+0x3C), then
 * every actor on the screen. */
extern "C" void COptionsMenu_Stop(u8 *self) {
    VA *obj;
    s32 i;

    Bg_ResetAllLayers(self);
    obj = (VA *) ((COptionsMenu *) self)->currentPage;
    obj->f3();
    for (i = 0; i < 4; i++) {
        obj = ((VA **) (self + 0x2C))[i];
        if (obj != 0) {
            obj->f1();
        }
        obj = ((VA **) (self + 0x3C))[i];
        if (obj != 0) {
            obj->f1();
        }
    }
    ActorList_DestroyAll((u8 *) gActorLists + gScreen * 0x34);
}
