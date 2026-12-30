/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

struct VA {
    virtual s32 f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

extern "C" {
void Sound_Play(s32 a);
u16 CControllerManager_GetTopType(void *a);
s32 GPMenu_IsToolOwned(void *a);
void GPMenu_CTabPockets_DiscardItem(void *a);
extern s32 gState;
extern GameWorld *gWorld;

/* Click in the Pockets tab: button 0 uses the chosen item or the selected tool if the player is free, button 1
 * discards the chosen item. */
void GPMenu_CActionButton_OnClick(u8 *self) {
    VA *tool;

    if (self[0x94] == 0) {
        return;
    }
    Sound_Play(0x16A);
    if (*(u16 *) (self + 0xA) == 0) {
        self = *(u8 **) (self + 0x90);
        if (*(s32 *) (self + 0x74) > -1) {
            if (CControllerManager_GetTopType((u8 *) (s32) gWorld->player + 0xE0) != 7) {
                return;
            }
            ((VA *) *(VA **) (self + *(s32 *) (self + 0x74) * 4 + 0x40))->f3(*(s32 *) (self + 0x74));
            return;
        }
        tool = *(VA **) ((u8 *) gState + *(s32 *) (self + 0xE0) * 4 + 0x4000 + 0x678);
        if (GPMenu_IsToolOwned(tool) == 0) {
            return;
        }
        if (tool->f0() == 0) {
            return;
        }
        if (CControllerManager_GetTopType((u8 *) (s32) gWorld->player + 0xE0) != 7) {
            return;
        }
        tool->f1();
        return;
    }
    GPMenu_CTabPockets_DiscardItem(*(void **) (self + 0x90));
}
}
