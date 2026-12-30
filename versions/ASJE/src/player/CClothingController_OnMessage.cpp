/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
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
    virtual void f9();
    virtual void f10();
    virtual void f11();
};

extern "C" s32 Actor_PlayAnim(void *, s32, s32, s32, s32);
extern "C" s32 Clothing_ChangeTo(void *);
extern "C" void *World_FindActor(s32, s32, s32);
extern "C" u8 *gState;
extern "C" s32 gWorld;

/* 0x29: applies the requested outfit (+0x28) to the player and ends the effect; 0x28: deletes the whirlwind object
 * 0x127. */
extern "C" s32 CClothingController_OnMessage(CClothingController *self, s32 message) {
    void *whirlwind;
    if (message == 0x29) {
        if ((self->desiredOutfit != gState[0x12]) || ((u8) self->forceChange != 0)) {
            Clothing_ChangeTo(gState + 0xC);
            self->finished = 1;
            whirlwind      = World_FindActor(gWorld, 0xB, 0x127);
            if (whirlwind != NULL) {
                Actor_PlayAnim(whirlwind, 0x8F, 0, 1, 0);
            }
            return 2;
        }
    } else if (message == 0x28) {
        whirlwind = World_FindActor(gWorld, 0xB, 0x127);
        if ((whirlwind != NULL) && (whirlwind != NULL)) {
            ((VA *) whirlwind)->f1();
        }
        return 2;
    }
    return 0;
}
