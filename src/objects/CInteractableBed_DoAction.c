/* compiler: 1.2/sp2p3 */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern u32 gScreen;
extern u8 *gWorld;
extern u8 *gGame;

void CControllerManager_SendMessage(void *a, s32 b, void *c, s32 d);
void IInteractable_SaveActions(void *p);
void Game_ShowPopup(void *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 CControllerManager_IsControllerActive(void *a, s32 b, s32 c);
s32 CControllerManager_KillByType(void *a, s32 b, s32 c);
void IInteractable_RestoreActions(void *p);
void GPMenu_CCore_RefreshTarget(void *a, void *b);
void IInteractable_RemoveAction(void *p, s32 q);
s32 IInteractableMonthly_DoAction(void *p, s32 q);

/* Bed: 0x0B sleep (message 0xA, occupancy links +0x134), 0x0A get up, 0x12 make the bed (message 0xF then the
 * action is removed). Popup 0xA1A if busy. */
s32 CInteractableBed_DoAction(u8 *self, u32 action) {
    s32 result;
    s32 slot;
    u8 *entry;

    entry = self + action;
    switch (entry[0x10]) {
        case 0xb:
            if (*(u32 *) (*(u8 **) (self + 4) + 0x134) == 0) {
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                *(u32 *) (*(u8 **) (gWorld + 0xf8) + 0x134) = *(u32 *) (self + 4);
                *(u32 *) (*(u8 **) (self + 4) + 0x134)      = *(u32 *) (gWorld + 0xf8);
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
                entry                 = self + *(s32 *) (self + 0xc);
                entry[0x10]           = 0xa;
                *(s32 *) (self + 0xc) = *(s32 *) (self + 0xc) + 1;
                *(s32 *) (self + 8)   = *(s32 *) (self + 8) + 1;
                result                = 5;
            } else {
                Game_ShowPopup(gGame, 0xa1a, -1, 0, 0, 1);
                result = 0;
            }
            break;
        case 0xa:
            if (CControllerManager_IsControllerActive(*(u8 **) (gWorld + 0xf8) + 0xe0, 8, 0) == 0) {
                result = 0;
                break;
            }
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            CControllerManager_KillByType(*(u8 **) (gWorld + 0xf8) + 0xe0, 8, 0);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            IInteractable_RestoreActions(self);
            GPMenu_CCore_RefreshTarget(*(u8 **) (gGame + 0xdac), *(u8 **) (self + 4));
            result = 6;
            break;
        case 0x12:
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
            IInteractable_RemoveAction(self, 0x12);
            result = 6;
            break;
        default:
            result = IInteractableMonthly_DoAction(self, action);
            break;
    }
    return result;
}
