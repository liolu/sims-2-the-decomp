/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void GPMenu_CCore_SetPortrait(s32, u16, u16);
void GPMenu_CTabInteract_UpdateTargets(void *);
void GPMenu_CTabInteract_UpdateActionButtons(void *);
void GPMenu_CTabInteract_ResetActions(void *);
void GPMenu_CTabInteract_DrawTargetName(void *);
void GPMenu_CTabInteract_UpdateKeys(void *);
void GPMenu_CTabInteract_HandleActionResult(void *, s32, s32);
extern void *gGame;

/* Updates the Interact tab: pending refresh, popup answer, nearby targets, keys and action buttons. */
void GPMenu_CTabInteract_Update(GPMenu_CTabInteract *self) {
    u8 popupDone;
    CPopupManager *popup;
    void *target;
    void *interactable;
    void *portrait;
    void *(*fn)(void *);
    s32 (*fn2)(void *);

    if (*((u8 *) &self->needsRefresh) != 0) {
        *((u8 *) &self->needsRefresh) = 0;
        popup                         = gGame;
        if (popup->popupState == 0) {
            target = self->currentTarget;
            if (target == NULL || (interactable = *(void **) (*(u8 **) target + 0x130)) == NULL ||
                *(s32 *) ((u8 *) target + 4) == 2) {
                GPMenu_CCore_SetPortrait((s32) self->core, 0xFFFF, 0xFFFF);
            } else {
                fn       = *(void *(**) (void *) )(*(u8 **) interactable + 0x1C);
                portrait = fn(interactable);
                GPMenu_CCore_SetPortrait((s32) self->core, *(u16 *) ((u8 *) portrait + 0xA), *(u16 *) ((u8 *) portrait + 0xC));
            }
            GPMenu_CTabInteract_ResetActions(self);
            GPMenu_CTabInteract_DrawTargetName(self);
        } else {
            *((u8 *) &self->needsRefresh) = 1;
        }
    }
    popup                    = gGame;
    popupDone                = *((u8 *) &popup->unk_19);
    *((u8 *) &popup->unk_19) = 0;
    if (popupDone != 0) {
        interactable = (void *) popup->popupId;
        if (interactable != NULL) {
            target = self->currentTarget;
            if (target != NULL && *(void **) (*(u8 **) target + 0x130) == interactable && *(s32 *) ((u8 *) target + 4) != 2) {
                fn2 = *(s32(**)(void *))(*(u8 **) interactable + 0x18);
                GPMenu_CTabInteract_HandleActionResult(self, fn2(interactable), 0);
            }
        }
    }
    GPMenu_CTabInteract_UpdateTargets(self);
    GPMenu_CTabInteract_UpdateKeys(self);
    target = self->currentTarget;
    if (self->previousTarget != target) {
        popup = gGame;
        if (popup->popupState == 0) {
            if (target == NULL || (interactable = *(void **) (*(u8 **) target + 0x130)) == NULL ||
                *(s32 *) ((u8 *) target + 4) == 2) {
                GPMenu_CCore_SetPortrait((s32) self->core, 0xFFFF, 0xFFFF);
            } else {
                fn       = *(void *(**) (void *) )(*(u8 **) interactable + 0x1C);
                portrait = fn(interactable);
                GPMenu_CCore_SetPortrait((s32) self->core, *(u16 *) ((u8 *) portrait + 0xA), *(u16 *) ((u8 *) portrait + 0xC));
            }
            GPMenu_CTabInteract_ResetActions(self);
            GPMenu_CTabInteract_DrawTargetName(self);
        } else {
            *((u8 *) &self->needsRefresh) = 1;
        }
    }
    GPMenu_CTabInteract_UpdateActionButtons(self);
}
