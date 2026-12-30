/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct W {
    s32 v;
} W;
extern "C" s32 Mem_New(s32, s32, s32);
extern "C" s32 CActorSprite_CtorAlloc(s32, s32);
extern "C" s32 CActorSprite_Setup(s32 *, s32, s32, W, s32, s32);

/* Allocates a 0x74-byte sprite, initializes it with CActorSprite_Setup and stores its address in self. */
extern "C" s32 CActorSprite_Create(s32 *self, s32 paletteSlot, s32 resource, W position, s32 a4, u8 a5) {
    s32 r;
    r = Mem_New(0x74, 0, 4);
    if (r != 0) {
        r = CActorSprite_CtorAlloc(r, 0);
    }
    self[0] = r;
    return CActorSprite_Setup(self, paletteSlot, resource, position, a4, a5);
}
