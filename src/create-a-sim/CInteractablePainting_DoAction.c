/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 gWorld;
extern u32 gScreen;
extern u8 data_0213f710;
extern s32 gGame;
extern s32 IInteractable_DoAction(void *, s32);
extern s32 CInteractablePainting_KeepAsFavorite(void *);
extern void CControllerManager_SendMessage(void *, s32, void *, s32);
extern void Game_ShowPopup(s32, s32, s32, s32, void *, s32);

/* Painting: a blank canvas is painted; otherwise 0x26 discards it (message 8) and 0x27 keeps it as favorite, after
 * a confirmation (message 0x989) if a favorite already exists. */
s32 CInteractablePainting_DoAction(void *self, s32 action) {
    u8 *bytes;
    u8 *p;
    s32 slot;
    s32 moved;
    u8 *t;
    u8 actionId;

    bytes = (u8 *) self;
    if ((*(u8 *) (((CInteractablePainting *) bytes)->painting + 0x300) & 1) == 0) {
        (*(GameWorld **) &gWorld)->player->user        = ((CInteractablePainting *) bytes)->actor;
        ((CInteractablePainting *) bytes)->actor->user = (*(GameWorld **) &gWorld)->player;
        return IInteractable_DoAction(self, action);
    }
    actionId = bytes[action + 0x10];
    switch (actionId) {
        case 0x26:
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            p = *(u8 **) &gWorld;
            CControllerManager_SendMessage(((u8 *) ((CInteractablePainting *) bytes)->actor) + 0x128, 8, *(u8 **) (p + 0xf8),
                                           2);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            ((CInteractablePainting *) bytes)->actionCount = 0;
            ((CInteractablePainting *) bytes)->insertIndex = 0;
            slot                                           = ((CInteractablePainting *) bytes)->actionCount;
            if (slot > ((CInteractablePainting *) bytes)->insertIndex) {
                do {
                    t     = bytes + (slot - 1);
                    moved = t[0x10];
                    t     = bytes + slot;
                    slot -= 1;
                    t[0x10] = moved;
                } while (slot > ((CInteractablePainting *) bytes)->insertIndex);
            }
            bytes[((CInteractablePainting *) bytes)->insertIndex + 0x10] = 0x25;
            ((CInteractablePainting *) bytes)->insertIndex += 1;
            ((CInteractablePainting *) bytes)->actionCount += 1;
            return 4;
        case 0x27:
            if ((*(u8 *) (&data_0213f710 + 0x20a) & 1) == 0) {
                return CInteractablePainting_KeepAsFavorite(self);
            }
            Game_ShowPopup(gGame, 0x989, -1, 2, self, 1);
            return 0;
    }
    return 4;
}
