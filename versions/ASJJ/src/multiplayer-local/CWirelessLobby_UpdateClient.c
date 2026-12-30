/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gState;
extern u8 *gGame;
extern u8 gWirelessSharedSeed;
extern u8 data_02141fe4;
extern u8 data_02141fe0;
extern u8 data_02141fe8;
extern u8 gLoadSave;
extern u8 *gStylus;
extern u8 data_021274c8;

void CWirelessLobby_DrawPlayerNames(void);
s32 WirelessPlayers_GetHighestAid(u8 *a);
void Game_OpenMenu(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void Random_SetSeed(s32 a);
void WH_Finalize(void);
s32 WH_End(void);
void WH_Reset(void);
void Mem_Delete(u8 *a);
void Sound_Play(s32 a);

static inline s32 hit(u8 *q) {
    // DECL-BEGIN
    u16 y   = *(u16 *) (q + 0x2c);
    u16 r26 = *(u16 *) (&data_021274c8 + 0x26);
    u16 r24 = *(u16 *) (&data_021274c8 + 0x24);
    u16 r22 = *(u16 *) (&data_021274c8 + 0x22);
    u16 r20 = *(u16 *) (&data_021274c8 + 0x20);
    u16 x   = *(u16 *) (q + 0x2a);
    // DECL-END
    if (x >= r20 && x < r20 + r24 && y >= r22 && y < r22 + r26) {
        return 1;
    }
    return 0;
}

static inline void fin(u8 *arg0) {
    u8 *st;
    *(s32 *) (arg0 + 0x24) = 0;
    Game_OpenMenu(gGame, 0x1e, 1, 0, 0, *(s32 *) (arg0 + 0x38));
    st = *(u8 **) (gState + 0x4000 + 0x7a4);
    if (st == 0) {
        return;
    }
    WH_Finalize();
    if (WH_End() == 0) {
        WH_Reset();
        while (WH_End() == 0) {
        }
    }
    Mem_Delete(*(u8 **) (gState + 0x4000 + 0x7a4));
    *(s32 *) (gState + 0x4000 + 0x7a4) = 0;
}

/* Waits for the host command: 3 Keelhaulin' cards, 4 Moogoo Monkey, 5 trade, 6 cancel; applies the received random
 * seed. The back button leaves. */
void CWirelessLobby_UpdateClient(CWirelessLobby *self) {
    u8 *session;
    s32 command;
    StylusState *stylus;

    CWirelessLobby_DrawPlayerNames();
    session = *(u8 **) (gState + 0x4000 + 0x7a4);
    session += 0x220;
    {
        typedef enum {
            O1C = 0x24
        } OE;
        OE o = O1C;
        if (WirelessPlayers_GetHighestAid(session + o) <= 0) {
            Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
            Game_OpenMenu(gGame, 0x2d, 1, 0xa20, 0, 0);
            return;
        }
    }
    session = *(u8 **) (gState + 0x4000 + 0x7a4);
    command = *(s32 *) (session + 0x228);
    switch (command) {
        case 3:
        case 4:
        case 5:
            Random_SetSeed(*(u16 *) (session + 0x224));
            *(u16 *) &gWirelessSharedSeed = *(u16 *) (*(u8 **) (gState + 0x4000 + 0x7a4) + 0x224);
            data_02141fe4                 = 3;
            data_02141fe0                 = 0;
            command                       = *(s32 *) (*(u8 **) (gState + 0x4000 + 0x7a4) + 0x228);
            switch (command) {
                case 3:
                    Game_OpenMenu(gGame, 0, 0, 0, 0, 0);
                    Game_OpenMenu(gGame, 0x10, 1, 1, 2, 0);
                    break;
                case 4:
                    Game_OpenMenu(gGame, 0x17, 0, 0, 0, 0);
                    Game_OpenMenu(gGame, 0x16, 1, 1, 2, data_02141fe8);
                    break;
                case 5:
                    Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
                    *(s32 *) (&gLoadSave + 0xa4) = self->saveSlot;
                    Game_OpenMenu(gGame, 0x30, 1, 5, 0, 0);
                    break;
            }
            return;
        case 6:
            fin(((u8 *) self));
            return;
        default:
            break;
    }
    ((u8 *) stylus) = gStylus;
    if ((((u32) (stylus->touching << 27)) >> 31) == 0) {
        return;
    }
    if (!hit(((u8 *) stylus))) {
        return;
    }
    *(s32 *) (self->backPressedSprite + 4) |= 1;
    *(s32 *) (self->backSprite + 4) &= ~1;
    Sound_Play(0x160);
    fin(((u8 *) self));
}
