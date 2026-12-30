/* compiler: 1.2/sp2p3 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern u32 gScreen;
extern u8 *gWorld;
extern u8 *gGame;

void CControllerManager_SendMessage(void *a, s32 b, void *c, s32 d);
void IInteractable_SaveActions(void *p);
void Game_ShowPopup(void *a, s32 b, s32 c, s32 d, s32 e, s32 f);
u16 CControllerManager_GetTopType(void *p);
s32 CControllerManager_IsControllerActive(void *a, s32 b, s32 c);
void IInteractable_RestoreActions(void *p);
void IInteractable_RefreshHud(void *p);
s32 IInteractablePlaceable_DoAction(void *p, s32 q);

/* Shower: 0x30 get in and 0x31 get out send message 0xA, 0x53 clean sends message 0xF if it is free; the rest
 * follows the furniture. */
s32 CInteractableShower_DoAction(u8 *self, u32 action) {
    s32 slot;
    u8 *entry;
    u8 *lastEntry;

    entry = self + action;
    if (entry[0x10] == 0x30) {
        if (CControllerManager_GetTopType(*(u8 **) (gWorld + 0xf8) + 0xe0) != 7) {
            return 0;
        }
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        CControllerManager_SendMessage(*(u8 **) (self + 4) + 0x128, 10, *(u8 **) (gWorld + 0xf8), 2);
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        IInteractable_SaveActions(self);
        slot = *(s32 *) (self + 8);
        if (slot > *(s32 *) (self + 0xc)) {
            do {
                u8 *src   = self + (slot - 1);
                u8 *dst   = self + slot;
                dst[0x10] = src[0x10];
                slot--;
            } while (slot > *(s32 *) (self + 0xc));
        }
        lastEntry             = self + *(s32 *) (self + 0xc);
        lastEntry[0x10]       = 0x31;
        *(s32 *) (self + 0xc) = *(s32 *) (self + 0xc) + 1;
        *(s32 *) (self + 8)   = *(s32 *) (self + 8) + 1;
        return 5;
    }
    if (entry[0x10] == 0x31) {
        if (CControllerManager_IsControllerActive(*(u8 **) (gWorld + 0xf8) + 0xe0, 8, 0) == 0) {
            return 0;
        }
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        CControllerManager_SendMessage(*(u8 **) (self + 4) + 0x128, 10, *(u8 **) (gWorld + 0xf8), 2);
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        IInteractable_RestoreActions(self);
        IInteractable_RefreshHud(self);
        return 6;
    }
    if (entry[0x10] == 0x53) {
        if (*(u32 *) (*(u8 **) (self + 4) + 0x134) == 0) {
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            CControllerManager_SendMessage(*(u8 **) (self + 4) + 0x128, 0xf, *(u8 **) (gWorld + 0xf8), 2);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            return 6;
        } else {
            Game_ShowPopup(gGame, 0xa1a, -1, 0, 0, 1);
            return 0;
        }
    }
    return IInteractablePlaceable_DoAction(self, action);
}
