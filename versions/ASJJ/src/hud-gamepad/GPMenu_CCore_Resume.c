/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_KillByType(s32, M2C_UNK, M2C_UNK);
M2C_UNK Actor_PlayAnim(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);
M2C_UNK Bg_ShowLayer(M2C_UNK);
void *CListManager_GetHead(s32);
M2C_UNK State_CatchUpClock(void *);
M2C_UNK RoomLight_Load(void *, s32);
extern GameState *gState;
extern GameWorld *gWorld;
extern s32 gScreen;
extern s32 data_027e0004;
extern M2C_UNK gActorLists;

/* Leaves pause: reads the clock again, shows the frozen actors, removes the player's wait controller, restores the
 * light and clears bit 8 of data_027e0004. */
void GPMenu_CCore_Resume(GPMenu_CCore *self) {
    CActor *actor;
    void *node;

    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    State_CatchUpClock(gState);
    node = CListManager_GetHead((gScreen * 0x34) + (s32) &gActorLists);
    if (node != NULL) {
        do {
            actor = M2C_FIELD(node, void **, 0);
            if ((M2C_FIELD(actor, volatile s32 *, 4) & 0x02000000) == 0x02000000) {
                M2C_FIELD(actor, volatile s32 *, 4) = (s32) (M2C_FIELD(actor, volatile s32 *, 4) & ~0x02000000);
                M2C_FIELD(actor, volatile s32 *, 4) = (s32) (M2C_FIELD(actor, volatile s32 *, 4) | 1);
            }
            node = M2C_FIELD(node, void **, 4);
        } while (node != NULL);
    }
    CControllerManager_KillByType(M2C_FIELD(gWorld, volatile s32 *, 0xF8) + 0xE0, 8, 0);
    if (M2C_FIELD(self, volatile u8 *, 0x10B) != 0) {
        Actor_PlayAnim(M2C_FIELD(gWorld, volatile s32 *, 0xF8), 0xAC, 1, 1, 0);
    }
    if (M2C_FIELD(self, volatile u8 *, 0x10A) != 0) {
        Bg_ShowLayer(3);
    }
    if ((M2C_FIELD(gWorld, volatile u8 *, 0xF0) != 0) && ((s32) M2C_FIELD(gState, volatile s32 *, 0x44c8) > 0)) {
        RoomLight_Load(gWorld->light, M2C_FIELD(gWorld, volatile s32 *, 0xF4));
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    data_027e0004 &= ~8;
    M2C_FIELD(self, volatile s32 *, 0x68) = 0;
}
