/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual M2C_UNK f4();
};
struct VC1 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual M2C_UNK f4();
};

extern "C" M2C_UNK CActorSprite_UpdateTiles(void *, M2C_UNK);

/* Prepares the drawing of the sprite: reloads its tiles if needed, then calls CActorSprite_DrawOam. */
extern "C" s32 CActorSprite_Draw(void *self) {
    s32 temp_r0;
    s32 temp_r0_2;

    CActorSprite_UpdateTiles(self, 1);
    ((VC0 *) (self))->f4();
    temp_r0_2 = ((CActorSprite *) self)->drawFlags & 0x10;
    if (temp_r0_2 == 0) {
        return temp_r0_2;
    }
    ((CActorSprite *) self)->velocity.x = ((CActorSprite *) self)->velocity.x | 0x10000000;
    ((VC1 *) (self))->f4();
    temp_r0                             = ((CActorSprite *) self)->velocity.x & ~0x10000000;
    ((CActorSprite *) self)->velocity.x = temp_r0;
    return temp_r0;
}
