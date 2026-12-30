/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gState;
extern u8 *gGame;
extern u16 gWirelessSharedSeed;
extern u8 data_02142384;
extern u8 data_02142380;
extern u8 data_02142388;
extern u8 gLoadSave;
extern u8 *gStylus;
extern u8 data_02127860;

void CWirelessLobby_DrawPlayerNames(void);
void Bg_ClearMapRect(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 WirelessPlayers_GetHighestAid(u8 *a);
s32 Wireless_CloseEntry(s32 a);
void Game_OpenMenu(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void Random_SetSeed(s32 a);
void WH_Finalize(void);
s32 WH_End(void);
void WH_Reset(void);
void Mem_Delete(u8 *a);
void Sound_Play(s32 a);
s32 Random_GetUpTo(s32 a);
void WirelessPacket_SetCommand(u8 *a, s32 b, s32 c);

static inline s32 hit(u32 x, u32 y) {
    u16 r26 = *(u16 *) (&data_02127860 + 0x26);
    u16 r24 = *(u16 *) (&data_02127860 + 0x24);
    u16 r22 = *(u16 *) (&data_02127860 + 0x22);
    u16 r20 = *(u16 *) (&data_02127860 + 0x20);
    if (x >= r20 && (s32) x < r20 + r24 && y >= r22 && (s32) y < r22 + r26) {
        return 1;
    }
    return 0;
}

static inline s32 hit2(u32 x, u32 y) {
    if (x >= 0xa8 && (s32) x < 0xd0 && y >= 0x20 && (s32) y < 0x40) {
        return 1;
    }
    return 0;
}

static inline void fin(u8 *arg0) {
    u8 *st;
    *(s32 *) (arg0 + 0x24) = 0;
    Game_OpenMenu(gGame, 0x1e, 1, 0, 0, *(s32 *) (arg0 + 0x38));
    st = *(u8 **) (gState + 0x4000 + 0x79c);
    if (st == 0) {
        return;
    }
    WH_Finalize();
    if (WH_End() == 0) {
        WH_Reset();
        while (WH_End() == 0) {
        }
    }
    Mem_Delete(*(u8 **) (gState + 0x4000 + 0x79c));
    *(s32 *) (gState + 0x4000 + 0x79c) = 0;
}

static inline void clr(void) {
    u8 *st                = *(u8 **) (gState + 0x4000 + 0x79c);
    st[0x480]             = 0;
    st[0x44c]             = 0;
    *(s32 *) (st + 0x440) = 0;
}

/* Host waiting room: from 2 players on, the start button sends command 3, 4 or 5 with a random seed; back sends 6. */
void CWirelessLobby_UpdateHost(CWirelessLobby *self) {
    u8 *sessionPart;
    s32 seed;
    u32 y;
    u8 *session;
    u32 x;
    StylusState *stylus;
    s32 command;

    CWirelessLobby_DrawPlayerNames();
    Bg_ClearMapRect(0, 0, 0xa0, 0x100, 0xc0);
    session = *(u8 **) (gState + 0x4000 + 0x79c);
    session += 0x220;
    {
        typedef enum {
            O1C = 0x1c
        } OE;
        OE o = O1C;
        if (WirelessPlayers_GetHighestAid(session + o) != 0) {
            *(s32 *) (self->unk_58 + 4) |= 1;
        } else {
            *(s32 *) (self->unk_58 + 4) &= ~1;
        }
    }
    session = *(u8 **) (gState + 0x4000 + 0x79c);
    command = *(s32 *) (session + 0x228);
    switch (command) {
        case 3:
        case 4:
        case 5:
            Random_SetSeed(*(u16 *) (session + 0x224));
            gWirelessSharedSeed = *(u16 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x224);
            data_02142384       = 2;
            data_02142380       = 1;
            command             = *(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x228);
            switch (command) {
                case 3:
                    Wireless_CloseEntry(0);
                    Game_OpenMenu(gGame, 0, 0, 0, 0, 0);
                    Game_OpenMenu(gGame, 0x10, 1, 1, 1, 0);
                    break;
                case 4:
                    Wireless_CloseEntry(0);
                    Game_OpenMenu(gGame, 0x17, 0, 0, 0, 0);
                    Game_OpenMenu(gGame, 0x16, 1, 1, 1, data_02142388);
                    break;
                case 5:
                    Wireless_CloseEntry(0);
                    Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
                    *(s32 *) (&gLoadSave + 0xa4) = self->saveSlot;
                    Game_OpenMenu(gGame, 0x30, 1, 0, 0, 0);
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
    if ((((u32) (stylus->touching << 27)) >> 31) != 0) {
        x = stylus->x;
        y = stylus->y;
        if (hit(x, y)) {
            *(s32 *) (self->backPressedSprite + 4) |= 1;
            *(s32 *) (self->backSprite + 4) &= ~1;
            Sound_Play(0x160);
            *(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x428) = 6;
            return;
        }
        switch (self->step) {
            case 1:
            case 3:
                if (data_02142388 > 1 && hit2(x, y)) {
                    *(s32 *) (self->unk_50 + 4) |= 1;
                    *(s32 *) (self->unk_58 + 4) &= ~1;
                    Sound_Play(0x159);
                    seed = Random_GetUpTo(5000);
                    if (self->step == 1) {
                        WirelessPacket_SetCommand(*(u8 **) (gState + 0x4000 + 0x79c) + 0x424, 3, seed);
                    } else {
                        WirelessPacket_SetCommand(*(u8 **) (gState + 0x4000 + 0x79c) + 0x424, 5, seed);
                    }
                    clr();
                    return;
                }
                break;
            case 2:
                if (data_02142388 > 1 && hit2(x, y)) {
                    *(s32 *) (self->unk_50 + 4) |= 1;
                    *(s32 *) (self->unk_58 + 4) &= ~1;
                    Sound_Play(0x159);
                    seed = Random_GetUpTo(5000);
                    WirelessPacket_SetCommand(*(u8 **) (gState + 0x4000 + 0x79c) + 0x424, 4, seed);
                    clr();
                    return;
                }
                break;
        }
    }
    sessionPart = session + 0x420;
    switch (self->step) {
        case 1:
            command = 0;
            break;
        case 2:
            command = 1;
            break;
        default:
            command = 2;
            break;
    }
    WirelessPacket_SetCommand(sessionPart + 4, command, 0);
}
