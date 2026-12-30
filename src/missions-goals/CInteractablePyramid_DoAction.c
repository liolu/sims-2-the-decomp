/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK State_SetFlag(s32, M2C_UNK, M2C_UNK);
M2C_UNK Treasure_PlaceSarcophagus(s32);
extern s32 gState;

/* Examines the pyramid: sets State flag 0x21, adds an item to the desert map (State +0x31C8) and removes the
 * action. */
s32 CInteractablePyramid_DoAction(CInteractablePyramid *self) {
    State_SetFlag(gState, 0x21, 1);
    Treasure_PlaceSarcophagus(gState + 0x31C8);
    self->actionCount = 0;
    self->insertIndex = 0;
    return 4;
}
