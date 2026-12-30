/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

class Alloc {};

struct Entry {
    u8 pad0[0x4a];
    u8 len;
    u8 pad4b[5];
    u16 name[0x38];
    s32 timer;
};

struct EntryVec {
    Entry *data;
    u32 count, cap;

    Entry *begin() {
        return data;
    }

    Entry *end() {
        return data + count;
    }

    u32 size() const {
        return count;
    }
};

struct Rc {
    u16 x, y, w, h;
};

struct Pos {
    s16 x, y;
};

struct Spr {
    s32 x0;
    u32 flags;
};

struct Btn {
    Spr *a;
    s32 pad4;
    Spr *b;
    s32 padc;
};

struct Menu {
    u8 pad0[0x24];
    s32 state;
    u8 pad28[6];
    u16 count;
    u8 pad30[8];
    s32 x38;
    u8 pad3c[8];
    Spr *x44;
    Spr *x48;
    u8 pad4c[4];
    Btn btn[4];
};

extern "C" {
char *Text_GetString(s32);
int sprintf(char *, const char *, ...);
void CWirelessLobby_DebugPrintf(const char *, ...);
Entry *CWirelessLobby_EraseHostEntry(EntryVec *, Entry *, Alloc);
void Mem_Set(void *, s32, u32);
void Bg_ClearMapRect(s32, s32, s32, s32, s32);
void Text_DrawLine(s32, s32, s32, char *, s32);
void WH_EndScan(void);
s32 WH_ChildConnect(s32, void *, s32);
void Sound_Play(s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
void WirelessPacket_SetCommand(void *, s32, s32);
void WH_Finalize(void);
s32 WH_End(void);
s32 WH_Reset(void);
void Mem_Delete(s32);

extern EntryVec gHostList;
extern const char data_02136b2c[];
extern const Pos data_02127954[];
extern const Rc data_02127974[];
extern u8 *gStylus;
extern s32 gGame;
extern u8 *gState;
extern s32 gWirelessLobbyStatus;
}

static inline s32 In(u8 *q, const Rc *rc) {
    u16 y  = *(u16 *) (q + 0x2c);
    u16 h  = rc->h;
    u16 w  = rc->w;
    u16 ry = rc->y;
    u16 rx = rc->x;
    u16 x  = *(u16 *) (q + 0x2a);
    if (x >= rx && x < rx + w && y >= ry && y < ry + h) {
        return 1;
    }
    return 0;
}

/* Shows up to 4 found hosts, drops those unseen for 90 frames and connects to the touched one; text 0xA21 on
 * failure. */
extern "C" void CWirelessLobby_UpdateHostList(Menu *lobby) {
    char buf[25];
    u8 i;
    s32 j;
    Entry *volatile it;
    Entry *volatile pos;
    Entry *volatile e;

    for (j = 0; j < 4; j++) {
        lobby->btn[j].a->flags &= ~1;
    }
    i = 0;
    sprintf(buf, Text_GetString(0x7f7));
    if (gHostList.size() != 0) {
        Entry *first = gHostList.begin();
        it           = first;
        if ((u32) first != (u32) gHostList.end()) {
            do {
                Entry *t = it;
                t->timer--;
                if (it->timer >= 0) {
                    ++it;
                } else {
                    CWirelessLobby_DebugPrintf(data_02136b2c);
                    pos = it;
                    it  = CWirelessLobby_EraseHostEntry(&gHostList, pos, Alloc());
                }
            } while (it != gHostList.end());
        }
        for (e = gHostList.begin(); e != gHostList.end() && i < 4; i++, ++e) {
            lobby->btn[i].b->flags |= 1;
            if (lobby->count != gHostList.size()) {
                s32 y, x;
                s32 n = 0;
                Mem_Set(buf, 0, sizeof(buf));
                for (; n < e->len; n++) {
                    buf[n] = e->name[n];
                }
                buf[n] = 0;
                x      = data_02127954[i].x;
                y      = data_02127954[i].y;
                Bg_ClearMapRect(0, (x - 5) / 8, (y - 5) / 8, 9, 3);
                Text_DrawLine(i * 0x2e + 0x29, x, y, buf, 0);
            }
            u8 *q = gStylus;
            if (((u32) (((StylusState *) q)->touching << 27) >> 31) != 0 && In(q, &data_02127974[i])) {
                WH_EndScan();
                if (WH_ChildConnect(5, e, 0) != 0) {
                    lobby->btn[i].a->flags |= 1;
                    lobby->btn[i].b->flags &= ~1;
                    Sound_Play(0x159);
                    lobby->state = 5;
                    Game_OpenMenu(gGame, 0x1e, 1, lobby->state, 1, lobby->x38);
                    Sound_Play(0x159);
                    gWirelessLobbyStatus = 2;
                    WirelessPacket_SetCommand(*(u8 **) (gState + 0x4000 + 0x79c) + 0x424, 0xd, 0);
                    return;
                }
                Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
                Game_OpenMenu(gGame, 0x2d, 1, 0xa21, 0, 0);
            }
        }
        if (lobby->count != gHostList.size()) {
            for (s32 k = i; k < 4; k++) {
                Bg_ClearMapRect(0, (data_02127954[k].x - 5) / 8, (data_02127954[k].y - 5) / 8, 10, 3);
            }
            lobby->count = gHostList.size();
        }
    } else if (lobby->count != 0) {
        lobby->count = 0;
        for (s32 k = 0; k < 4; k++) {
            Bg_ClearMapRect(0, (data_02127954[k].x - 5) / 8, (data_02127954[k].y - 5) / 8, 10, 3);
        }
    }
    u8 *q = gStylus;
    if (((u32) (((StylusState *) q)->touching << 27) >> 31) != 0 && In(q, &data_02127974[4])) {
        lobby->x44->flags |= 1;
        lobby->x48->flags &= ~1;
        Sound_Play(0x160);
        lobby->state = 0;
        Game_OpenMenu(gGame, 0x1e, 1, 0, 0, lobby->x38);
        if (*(s32 *) (gState + 0x4000 + 0x79c) == 0) {
            return;
        }
        WH_Finalize();
        if (WH_End() == 0) {
            WH_Reset();
            while (WH_End() == 0) {
            }
        }
        Mem_Delete(*(s32 *) (gState + 0x4000 + 0x79c));
        *(s32 *) (gState + 0x4000 + 0x79c) = 0;
        return;
    }
    WirelessPacket_SetCommand(*(u8 **) (gState + 0x4000 + 0x79c) + 0x424, 0xd, 0);
}
