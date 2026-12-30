/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s32 State_GetFlag(u8 *, s32);
s32 Hotel_IsRoomBuilt(u8 *, s32);
s32 Goal_IsUnlocked(u8 *, s32);
extern u8 IInteractable_vtable;
extern u8 CInteractableElevator_vtable;
extern u8 *gState;
extern u8 *gWorld;

static inline void ins(u8 *p, s32 c) {
    s32 i;
    s32 v;
    u8 *t;

    i = *(s32 *) (p + 8);
    if (i > *(s32 *) (p + 0xC)) {
        do {
            t = p + (i - 1);
            v = t[0x10];
            t = p + i;
            i -= 1;
            t[0x10] = v;
        } while (i > *(s32 *) (p + 0xC));
    }
    t                  = p + *(s32 *) (p + 0xC);
    t[0x10]            = c;
    *(s32 *) (p + 0xC) = *(s32 *) (p + 0xC) + 1;
    *(s32 *) (p + 8)   = *(s32 *) (p + 8) + 1;
}

/* Builds the list of floors offered from the current room; penthouse and terrace must be built. With flag 0x2E the
 * access must be hacked: goal 0x1F and State+0x5F of at least 5. */
u8 *CInteractableElevator_Ctor(u8 *self, u8 *actor) {
    ((CInteractableElevator *) self)->vtable           = &IInteractable_vtable;
    *(u8 **) (self + 4)                                = actor;
    ((CInteractableElevator *) self)->actionCount      = 0;
    ((CInteractableElevator *) self)->insertIndex      = 0;
    ((CInteractableElevator *) self)->savedActionCount = 0;
    ((CInteractableElevator *) self)->unk_1C           = 1;
    ((CInteractableElevator *) self)->vtable           = &CInteractableElevator_vtable;
    switch (((GameWorld *) gWorld)->roomId) {
        case 13:
            if (Hotel_IsRoomBuilt(((GameState *) gState)->hotel, 0x13) != 0) {
                ins(self, 0x4D);
            }
            if (State_GetFlag(gState, 0x2E) == 0) {
                if (Hotel_IsRoomBuilt(((GameState *) gState)->hotel, 0x14) != 0) {
                    ins(self, 0x4C);
                }
            } else if (Goal_IsUnlocked((u8 *) &((GameState *) gState)->mission, 0x1F) != 0 &&
                       ((GameState *) gState)->mechanical >= 5) {
                ins(self, 0x50);
            }
            ins(self, 0x4B);
            break;
        case 27:
            if (Hotel_IsRoomBuilt(((GameState *) gState)->hotel, 0x13) != 0) {
                ins(self, 0x4D);
            }
            if (State_GetFlag(gState, 0x2E) == 0) {
                if (Hotel_IsRoomBuilt(((GameState *) gState)->hotel, 0x14) != 0) {
                    ins(self, 0x4C);
                }
            } else if (Goal_IsUnlocked((u8 *) &((GameState *) gState)->mission, 0x1F) != 0 &&
                       ((GameState *) gState)->mechanical >= 5) {
                ins(self, 0x50);
            }
            ins(self, 0x4A);
            break;
        case 20:
            if (Hotel_IsRoomBuilt(((GameState *) gState)->hotel, 0x13) != 0) {
                ins(self, 0x4D);
            }
            ins(self, 0x4B);
            ins(self, 0x4A);
            break;
        case 19:
            if (State_GetFlag(gState, 0x2E) == 0) {
                if (Hotel_IsRoomBuilt(((GameState *) gState)->hotel, 0x14) != 0) {
                    ins(self, 0x4C);
                }
            } else if (Goal_IsUnlocked((u8 *) &((GameState *) gState)->mission, 0x1F) != 0 &&
                       ((GameState *) gState)->mechanical >= 5) {
                ins(self, 0x50);
            }
            ins(self, 0x4B);
            ins(self, 0x4A);
            break;
    }
    return self;
}
