/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020262b4Obj {
    u8 unk_00[4];
    s32 unk_04;
    u8 unk_08[0xB];
    s8 unk_13;
} Func020262b4Obj;

M2C_UNK CActorCharacter_InitBehaviour(s32);

/* Calls CActorCharacter_InitBehaviour again to recreate the controllers and interaction of the actor, then
 * finishes; used for stuck NPCs. */
void CRebootAIController_Update(void *self) {
    Func020262b4Obj *controller = self;

    CActorCharacter_InitBehaviour(controller->unk_04);
    controller->unk_13 = 1;
}
