/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02091060Obj {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[1]; /* indexed by arg1, real length unknown */
} Func02091060Obj;

void IInteractable_DoAction(M2C_UNK, M2C_UNK);
void IInteractableMonthly_DoAction(M2C_UNK, M2C_UNK);

/* Decorative furniture: "Admire" (0x0D) goes through the base action (message 0xA); pick up, move and buy follow
 * IInteractableMonthly. */
void CInteractableDecorative_DoAction(s32 interaction, s32 action) {
    Func02091060Obj *actionList = (Func02091060Obj *) interaction;

    if (actionList->unk_10[action] == 0xD) {
        IInteractable_DoAction(interaction, action);
        return;
    }
    IInteractableMonthly_DoAction(interaction, action);
}
