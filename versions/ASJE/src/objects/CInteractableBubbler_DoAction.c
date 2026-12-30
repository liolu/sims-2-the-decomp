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
void IInteractable_RestoreActions(void *p);
void IInteractable_RefreshHud(void *p);
s32 IInteractablePlaceable_DoAction(void *p, s32 q);

/* "Massage Bubbler"hot tub: use (0) sends message 0xA and leaves only"Stop"; 0x0C stops and restores the actions.
 * Popup 0xA1A if busy. */
s32 CInteractableBubbler_DoAction(u8 *self, u32 action) {
    s32 slot;
    u8 *entry;

    entry = self + action;
    switch (entry[0x10]) {
        case 0:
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
                {
                    u8 *end   = self + *(s32 *) (self + 0xc);
                    end[0x10] = 0xc;
                }
                *(s32 *) (self + 0xc) = *(s32 *) (self + 0xc) + 1;
                *(s32 *) (self + 8)   = *(s32 *) (self + 8) + 1;
                return 5;
            }
            Game_ShowPopup(gGame, 0xa1a, -1, 0, 0, 1);
            return 0;
        case 0xc:
            if (CControllerManager_GetTopType(*(u8 **) (gWorld + 0xf8) + 0xe0) != 8) {
                return 0;
            }
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            CControllerManager_SendMessage(*(u8 **) (gWorld + 0xf8) + 0x128, 2, 0, 2);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            IInteractable_RestoreActions(self);
            IInteractable_RefreshHud(self);
            return 6;
        default:
            return IInteractablePlaceable_DoAction(self, action);
    }
}
