/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Crc {
    u16 v;
} Crc;

typedef struct Rec {
    u8 unk_00[0x1C];
    Crc crc;
    u8 unk_1E[2];
    u32 frame;
    u16 mask;
    u8 unk_26[6];
    u8 ready;
    u8 unk_2D[0x17];
} Rec;

typedef struct Sync {
    u8 unk_00[0x20];
    u8 send[0x200];
    Rec recs[4];
    u8 unk_330[0x420 - 0x330];
    Rec own;
    u8 valid[4];
    Crc hist[12];
    u8 active;
} Sync;

extern void *gGame;

void MI_CpuCopy8(void *src, void *dst, u32 size);
s32 WH_GetSystemState(void);
s32 WH_StepDataSharing(void *);
void *WH_GetSharedDataAdr(u16);
s32 Wireless_GetLobbyStatus(void);
void Game_OpenMenu(void *, s32, s32, s32, s32, s32);
Rec *WirelessSession_GetRecord(Sync *, s32);
s32 WirelessPlayers_IsConnected(void *, u16);
s32 WirelessChecksum_Equals(Crc *, Crc *);
void WirelessChecksum_Dtor(Crc *);
void VBlankIntrWait(void);

static inline s32 Exchange(Sync *s) {
    u16 i;
    void *src;
    Rec *dst;

    MI_CpuCopy8(&s->own, s->send, 0x44);
    if (WH_GetSystemState() == 5) {
        while (WH_StepDataSharing(s->send) == 0) {
            if (WH_GetSystemState() != 5) {
                return 0;
            }
            VBlankIntrWait();
        }
        for (i = 0; i < 4; i++) {
            src = WH_GetSharedDataAdr(i);
            dst = &s->recs[i];
            if (src != NULL) {
                MI_CpuCopy8(src, dst, 0x44);
                s->valid[i] = 1;
            } else {
                s->valid[i] = 0;
            }
        }
    } else {
        if (Wireless_GetLobbyStatus() != 0) {
            Game_OpenMenu(gGame, 0x2E, 0, 0, 0, 0);
            Game_OpenMenu(gGame, 0x2D, 1, 0xA20, 0, 0);
        }
        for (i = 0; i < 3; i++) {
            s->valid[i] = 0;
        }
    }
    return 1;
}

static inline s32 Check(Sync *s) {
    s32 i;
    u16 idx;
    Crc c;
    Crc *h;

    if (WirelessSession_GetRecord(s, -1)->frame != 0 && WirelessSession_GetRecord(s, -1)->ready != 0) {
        for (i = 0; i < 4; i++) {
            if (WirelessPlayers_IsConnected(&WirelessSession_GetRecord(s, 0)->crc, i) != 0) {
                idx = WirelessSession_GetRecord(s, i)->frame & 0xB;
                c   = WirelessSession_GetRecord(s, i)->crc;
                h   = &s->hist[idx];
                if (WirelessChecksum_Equals(h, &c) == 0) {
                    WirelessChecksum_Dtor(h);
                    WirelessChecksum_Dtor(&c);
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* Sends the player's packet (0x44 bytes) and receives those of the 4 consoles; returns 1 if the link drops, 2 if
 * the games are out of sync, else 0. */
s32 WirelessSession_Exchange(Sync *session) {
    if (session->active != 0) {
        session->own.frame++;
        session->hist[(u16) (session->own.frame & 0xB)].v = session->own.crc.v;
    }
    if (Exchange(session) == 0) {
        return 1;
    }
    if (session->active != 0) {
        if (Check(session) == 0) {
            return 2;
        }
    }
    return 0;
}
