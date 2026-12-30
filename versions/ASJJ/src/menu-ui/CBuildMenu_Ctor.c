/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CBuildMenu_vtable;
void CMenu_Ctor(void *, s32, s32, s32, s32);
void Mem_Set(void *, s32, s32);

/* Construction menu constructor (menu 0x20): keeps the two actors actorA and actorB at +0xD0 and +0xD4 and clears
 * the buttons. */
void *CBuildMenu_Ctor(void *self, s32 actorA, s32 actorB, s32 arg3) {
    u8 *bytes;
    bytes = (u8 *) self;
    CMenu_Ctor(self, 32, actorA, actorB, arg3);
    *(u8 **) bytes         = &CBuildMenu_vtable;
    *(s32 *) (bytes + 56)  = 0;
    *(s32 *) (bytes + 60)  = 0;
    *(s32 *) (bytes + 64)  = 0;
    *(s32 *) (bytes + 68)  = 0;
    *(s32 *) (bytes + 208) = actorA;
    *(s32 *) (bytes + 212) = actorB;
    Mem_Set(bytes + 36, 0, 20);
    return self;
}
