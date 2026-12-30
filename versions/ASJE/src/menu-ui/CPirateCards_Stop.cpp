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
};

extern "C" M2C_UNK CPirateCards_StartRound(...);
extern "C" M2C_UNK ActorList_DestroyAll(s32);
extern "C" M2C_UNK Bg_ResetAllLayers(void);
extern "C" M2C_UNK Screen_DisableBlend(void);
extern "C" M2C_UNK Music_StopAll(void);
extern "C" M2C_UNK Sound_StopAll(void);
extern "C" s32 gScreen;
extern "C" u8 gActorLists[];

/* Closes the CPirateCards menu if +0x2F3 is 1: destroys its sub-menus and lists, removes the actors of both
 * screens and stops the sound. */
extern "C" void CPirateCards_Stop(void *self) {
    s32 isStarted = ((CPirateCards *) self)->isStarted;
    if (isStarted != 1) {
        return;
    }
    CPirateCards_StartRound(self, isStarted);
    ((VA *) ((u8 *) self + 0x58))->f7();
    ((VA *) ((u8 *) self + 0x24))->f7();
    Bg_ResetAllLayers();
    ActorList_DestroyAll((s32) (gActorLists + gScreen * 0x34));
    Screen_DisableBlend();
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    ActorList_DestroyAll((s32) (gActorLists + gScreen * 0x34));
    Screen_DisableBlend();
    Bg_ResetAllLayers();
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Sound_StopAll();
    Music_StopAll();
}
