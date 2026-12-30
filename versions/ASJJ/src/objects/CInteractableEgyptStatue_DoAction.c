/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Hotel_StartStatueOffering(void *);
extern u8 *gState;

/* Feeds the Egyptian statue 1 (0x57) or 5 (0x58) gourds: State +0x26 goes down, State +0x44D0 goes up to 10, and
 * its 7-day timer restarts. */
s32 CInteractableEgyptStatue_DoAction(u8 *self, s32 action) {
    u8 *state;
    u8 *entry;
    s32 gourds;
    s32 moved;
    s32 offered;
    s32 slot;
    s32 insertPos;

    gourds = (self + action)[0x10];
    state  = gState;
    switch (gourds) {
        case 0x57:
            *(s32 *) (state + 0x4008 + 0x4c8) = *(s32 *) (state + 0x4008 + 0x4c8) + 1;
            ((GameState *) state)->player[14] = ((GameState *) state)->player[14] - 1;
            Hotel_StartStatueOffering(((GameState *) state)->hotel);
            break;
        case 0x58:
            *(s32 *) (state + 0x4008 + 0x4c8) = *(s32 *) (state + 0x4008 + 0x4c8) + 5;
            ((GameState *) state)->player[14] = ((GameState *) state)->player[14] - 5;
            Hotel_StartStatueOffering(((GameState *) state)->hotel);
            break;
    }
    ((CInteractableEgyptStatue *) self)->actionCount = 0;
    ((CInteractableEgyptStatue *) self)->insertIndex = 0;
    state                                            = gState;
    offered                                          = *(s32 *) (state + 0x4008 + 0x4c8);
    gourds                                           = ((GameState *) state)->player[14];
    if (offered < 10 && gourds != 0) {
        slot      = ((CInteractableEgyptStatue *) self)->actionCount;
        insertPos = ((CInteractableEgyptStatue *) self)->insertIndex;
        if (slot > insertPos) {
            do {
                entry = self + (slot - 1);
                moved = entry[0x10];
                entry = self + slot;
                slot -= 1;
                entry[0x10] = moved;
                insertPos   = ((CInteractableEgyptStatue *) self)->insertIndex;
            } while (slot > insertPos);
        }
        entry                                            = self + insertPos;
        entry[0x10]                                      = 0x57;
        ((CInteractableEgyptStatue *) self)->insertIndex = ((CInteractableEgyptStatue *) self)->insertIndex + 1;
        ((CInteractableEgyptStatue *) self)->actionCount = ((CInteractableEgyptStatue *) self)->actionCount + 1;
        if (offered + 5 < 10 && gourds >= 5) {
            slot      = ((CInteractableEgyptStatue *) self)->actionCount;
            insertPos = ((CInteractableEgyptStatue *) self)->insertIndex;
            if (slot > insertPos) {
                do {
                    entry = self + (slot - 1);
                    moved = entry[0x10];
                    entry = self + slot;
                    slot -= 1;
                    entry[0x10] = moved;
                    insertPos   = ((CInteractableEgyptStatue *) self)->insertIndex;
                } while (slot > insertPos);
            }
            entry                                            = self + insertPos;
            entry[0x10]                                      = 0x58;
            ((CInteractableEgyptStatue *) self)->insertIndex = ((CInteractableEgyptStatue *) self)->insertIndex + 1;
            ((CInteractableEgyptStatue *) self)->actionCount = ((CInteractableEgyptStatue *) self)->actionCount + 1;
        }
    }
    return 4;
}
