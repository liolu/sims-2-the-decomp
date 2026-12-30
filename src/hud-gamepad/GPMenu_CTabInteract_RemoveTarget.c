/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Screen_PopCurrent();
M2C_UNK Screen_PushCurrent();
void *CListManager_GetHead();
M2C_UNK GPMenu_CCore_SetPortrait();
M2C_UNK GPMenu_CTabInteract_ResetActions();
M2C_UNK GPMenu_CTabInteract_DrawTargetName();
void *GPMenu_CTabInteract_FindNextTarget();
extern CPopupManager *gGame;

/* Makes the target linked to actor actor disappear over 6 frames; if it was the current target, picks another one
 * and refreshes the display. */
void GPMenu_CTabInteract_RemoveTarget(GPMenu_CTabInteract *self, s32 actor) {
    void **interactable;
    void *portrait;
    void *item;
    void *target;
    void *node;

    Screen_PushCurrent(1);
    node = CListManager_GetHead((u8 *) self + 0x298);
    if (node != NULL) {
        do {
            item = M2C_FIELD(node, void **, 0);
            if (M2C_FIELD(item, s32 *, 0) == actor) {
                M2C_FIELD(item, s32 *, 4) = 2;
                M2C_FIELD(item, s32 *, 8) = 6;
                if (item == self->currentTarget) {
                    self->currentTarget = GPMenu_CTabInteract_FindNextTarget(self, node);
                    if (gGame->popupState == 0) {
                        target = self->currentTarget;
                        if ((target == NULL) ||
                            (interactable = M2C_FIELD(M2C_FIELD(target, void **, 0), void ***, 0x130),
                             (interactable == NULL)) ||
                            (M2C_FIELD(target, s32 *, 4) == 2)) {
                            GPMenu_CCore_SetPortrait((s32) self->core, 0xFFFFU, 0xFFFFU);
                        } else {
                            portrait = M2C_FIELD(*interactable, void *(**) (), 0x1C)(interactable);
                            GPMenu_CCore_SetPortrait((s32) self->core, M2C_FIELD(portrait, u16 *, 0xA),
                                                     M2C_FIELD(portrait, u16 *, 0xC));
                        }
                        GPMenu_CTabInteract_ResetActions(self);
                        GPMenu_CTabInteract_DrawTargetName(self);
                    } else {
                        self->needsRefresh = 1;
                    }
                }
            }
            node = M2C_FIELD(node, void **, 4);
        } while (node != NULL);
    }
    Screen_PopCurrent();
}
