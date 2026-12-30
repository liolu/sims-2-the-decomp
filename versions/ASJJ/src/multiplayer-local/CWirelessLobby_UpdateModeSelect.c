/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
extern void Mem_Delete(s32);
extern void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
extern s32 Random_GetUpTo(s32);
extern void WirelessPacket_SetCommand(void *, s32, s32);
extern s32 WH_End(void);
extern void WH_StartMeasureChannel(void);
extern s32 WH_ParentConnect(s32, s32, s32, s32, s32);
extern s32 WH_GetMeasureChannel(void);
extern s32 WH_GetSystemState(void);
extern void WH_Finalize(void);
extern void WH_Reset(void);
extern void CWirelessLobby_OpenSession(void *);
extern void CWirelessLobby_DebugPrintf(void *);
extern void Sound_Play(s32);
typedef struct {
    u16 x, y, w, h;
} Rc;
extern Rc data_021274c8[];
extern u8 data_021365f0[];
extern u8 data_02136604[];
extern s32 gGame;
extern StylusState *gStylus;
extern u8 *gState;
extern s8 data_02141fe4;
extern s32 gWirelessLobbyStatus;

/* Handles the lobby choice: host one of the 3 games (measure the channel, then create the game), join, or go back. */
void CWirelessLobby_UpdateModeSelect(CWirelessLobby *self) {
    s8 choice;
    s32 i;
    u32 x, y;
    u32 *sprite;
    s32 seed;
    s32 channel;
    choice = -1;
    if (((u32) (gStylus->touching << 27) >> 31) == 0) {
        return;
    }
    x = gStylus->x;
    y = gStylus->y;
    for (i = 0; i < 5; i++) {
        s32 hit;
        u16 e0 = data_021274c8[i].x;
        u16 e3 = data_021274c8[i].h;
        u16 e2 = data_021274c8[i].w;
        u16 e1 = data_021274c8[i].y;
        if (x >= e0 && (s32) x < (s32) (e0 + e2) && y >= e1 && (s32) y < (s32) (e1 + e3)) {
            hit = 1;
        } else {
            hit = 0;
        }
        if (hit != 0) {
            choice = (s8) (u8) i;
            break;
        }
    }
    switch (choice) {
        case 2:
            CWirelessLobby_OpenSession(self);
            sprite    = (u32 *) self->unk_70;
            sprite[1] = sprite[1] | 1;
            sprite    = (u32 *) self->unk_78;
            sprite[1] = sprite[1] & ~1;
            Sound_Play(0x159);
            self->step = 1;
            Game_OpenMenu(gGame, 0x1E, 1, self->step, 1, self->saveSlot);
            Sound_Play(0x159);
            WH_StartMeasureChannel();
            seed = Random_GetUpTo(0xFFFF);
            do {
                if (WH_GetSystemState() == 7) {
                    break;
                }
            } while (WH_GetSystemState() != 9);
            if (WH_GetSystemState() == 7) {
                CWirelessLobby_DebugPrintf(&data_021365f0);
                channel = WH_GetMeasureChannel();
                CWirelessLobby_DebugPrintf(&data_02136604);
                if (WH_ParentConnect(4, (u16) seed, channel, 1, 0) != 0) {
                    gWirelessLobbyStatus = 1;
                }
            }
            WirelessPacket_SetCommand((void *) (*(u8 **) ((u8 *) gState + 0x4000 + 0x7a4) + 0x424), 0, 0);
            return;
        case 1:
            CWirelessLobby_OpenSession(self);
            sprite    = (u32 *) self->unk_60;
            sprite[1] = sprite[1] | 1;
            sprite    = (u32 *) self->unk_68;
            sprite[1] = sprite[1] & ~1;
            Sound_Play(0x159);
            self->step = 2;
            Game_OpenMenu(gGame, 0x1E, 1, self->step, 1, self->saveSlot);
            Sound_Play(0x159);
            WH_StartMeasureChannel();
            seed = Random_GetUpTo(0xFFFF);
            do {
                if (WH_GetSystemState() == 7) {
                    break;
                }
            } while (WH_GetSystemState() != 9);
            if (WH_GetSystemState() == 7) {
                CWirelessLobby_DebugPrintf(&data_021365f0);
                channel = WH_GetMeasureChannel();
                CWirelessLobby_DebugPrintf(&data_02136604);
                if (WH_ParentConnect(4, (u16) seed, channel, 2, 0) != 0) {
                    gWirelessLobbyStatus = 1;
                }
            }
            WirelessPacket_SetCommand((void *) (*(u8 **) ((u8 *) gState + 0x4000 + 0x7a4) + 0x424), 1, 0);
            return;
        case 0:
            CWirelessLobby_OpenSession(self);
            sprite    = (u32 *) self->unk_50;
            sprite[1] = sprite[1] | 1;
            sprite    = (u32 *) self->unk_58;
            sprite[1] = sprite[1] & ~1;
            Sound_Play(0x159);
            self->step = 3;
            Game_OpenMenu(gGame, 0x1E, 1, self->step, 1, self->saveSlot);
            Sound_Play(0x159);
            WH_StartMeasureChannel();
            seed = Random_GetUpTo(0xFFFF);
            do {
                if (WH_GetSystemState() == 7) {
                    break;
                }
            } while (WH_GetSystemState() != 9);
            if (WH_GetSystemState() == 7) {
                CWirelessLobby_DebugPrintf(&data_021365f0);
                channel = WH_GetMeasureChannel();
                CWirelessLobby_DebugPrintf(&data_02136604);
                if (WH_ParentConnect(4, (u16) seed, channel, 1, 0) != 0) {
                    gWirelessLobbyStatus = 1;
                }
            }
            WirelessPacket_SetCommand((void *) (*(u8 **) ((u8 *) gState + 0x4000 + 0x7a4) + 0x424), 2, 0);
            return;
        case 3:
            CWirelessLobby_OpenSession(self);
            sprite    = (u32 *) self->unk_80;
            sprite[1] = sprite[1] | 1;
            sprite    = (u32 *) self->unk_88;
            sprite[1] = sprite[1] & ~1;
            Sound_Play(0x159);
            self->step = 4;
            Game_OpenMenu(gGame, 0x1E, 1, self->step, 1, self->saveSlot);
            Sound_Play(0x159);
            return;
        case 4:
            sprite        = (u32 *) self->backPressedSprite;
            sprite[1]     = sprite[1] | 1;
            sprite        = (u32 *) self->backSprite;
            sprite[1]     = sprite[1] & ~1;
            data_02141fe4 = 1;
            Sound_Play(0x160);
            Game_OpenMenu(gGame, 0x18, 0, 0, 0, 0);
            Game_OpenMenu(gGame, 0, 1, 0, 0, 0);
            if (*(u32 *) (gState + 0x4000 + 0x7a4) == 0) {
                return;
            }
            WH_Finalize();
            if (WH_End() == 0) {
                WH_Reset();
                while (WH_End() == 0) {
                }
            }
            Mem_Delete(*(s32 *) (gState + 0x4000 + 0x7a4));
            *(u32 *) (gState + 0x4000 + 0x7a4) = 0;
            return;
        default:
            return;
    }
}
