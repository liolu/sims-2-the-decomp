/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 a;
    s32 b;
    u16 f8;
    u16 fa;
    s32 c;
    s32 d;
} S;

typedef struct {
    s16 x;
    s16 y;
} P;

extern u8 gLoadSave[];
extern u8 *gState;
extern u8 data_0213d7d4[];
extern P data_02127964[];
extern u8 data_021424c8;

void String_Copy(u8 *, u8 *);
void Bg_FillMapRect(s32, s32, s32, s32, s32, s16);
void Mem_Set(void *, s32, s32);
u16 WH_GetCurrentAid(void);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
void strcpy(void *, void *);

static inline u8 *GetPlayer(s32 idx) {
    u8 *g = *(u8 **) (gState + 0x479c);
    if (idx < 0) {
        idx = WH_GetCurrentAid();
    }
    return g + 0x220 + idx * 0x44;
}

/* Redraws the connected player names when the mask changes and returns their count (also kept in data_021424c8). */
u8 CWirelessLobby_DrawPlayerNames(CWirelessLobby *self) {
    u8 name[0x34];
    S lobbyInfo;
    u16 y    = 0x29;
    u8 count = 0;
    s32 i;

    String_Copy(((GameState *) gState)->wirelessSession + 0x434, data_0213d7d4 + *(s32 *) (gLoadSave + 0xa4) * 0x30);
    lobbyInfo = *(S *) (((GameState *) gState)->wirelessSession + 0x23c);
    if (lobbyInfo.f8 != self->shownPlayerMask) {
        self->shownPlayerMask = lobbyInfo.f8;
        Bg_FillMapRect(0, 0, 4, 0x20, 0x13, 0);
        for (i = 0; i < 4; i++) {
            y += 0x2e;
            if (lobbyInfo.f8 & (1 << (u16) i)) {
                Mem_Set(name, 0, 0x32);
                strcpy(name, GetPlayer(i) + 0x14);
                if ((s8) name[0] != 0) {
                    Text_DrawLine(y, data_02127964[i].x, data_02127964[i].y, name, 0);
                } else {
                    self->shownPlayerMask = 0;
                }
                count++;
            }
        }
        data_021424c8 = count;
    }
    return count;
}
