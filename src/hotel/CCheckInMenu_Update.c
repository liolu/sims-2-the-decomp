/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 type;
    u8 a;
    u8 b;
    u16 w;
    u8 c;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 rest : 5;
} MsgS;
typedef union {
    MsgS s;
    s32 w[2];
} Msg;

typedef struct {
    s32 a, b, c, wd;
} Dt;

typedef struct {
    u8 pad0[6];
    u16 trig;
} Pad;

typedef struct {
    u8 b0 : 4;
    u8 touching : 1;
    u8 b5 : 3;
    u8 pad1[0x29];
    u16 x;
    u16 y;
} Touch;

typedef struct {
    u8 raw[0x2c];
} Rec;

typedef struct {
    u8 pad0[0x21dc];
    Rec recs[1];
    u8 pad1[0x41f8 - 0x21dc - 0x2c];
    u8 grp[1];
} Game;

typedef struct {
    s32 f0;
    u32 flags;
} Spr;

typedef struct {
    u8 pad0[0xa];
    u16 idx;
    u8 padC[0x124];
    void *f130;
} Sim;

typedef struct {
    u8 pad0[0xf8];
    s32 fF8;
} Engine;

typedef struct {
    u8 pad0[0x24];
    u8 dirty;
    u8 f25;
    u8 mode;
    u8 f27;
    Sim *sim;
    Spr *over;
    Spr *back;
} O;

extern Pad *gPad;
extern s32 gGame;
extern Touch *gStylus;
extern Game *gState;
extern Engine *gWorld;
extern u8 data_ov004_0214a798[];
extern u8 data_ov004_0214a7a0[];
extern u8 data_ov004_0214a7a8[];

void CCheckInMenu_DrawText(O *, s32 *);
void Sound_Play(s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
s32 Npc_IsRoomVacant(Rec *, s32);
s32 Hotel_IsRoomBuilt(u8 *, s32);
s32 State_GetFlag(Game *, s32);
void Npc_CheckIn(Rec *, s32, s32);
void CInteractableNPC_ResetActions(void *, Sim *);
void Npc_GetStayEndTime(s32 *, Rec *);
void Time_GetDate(Dt *, s32 *);
u8 *Text_GetString(s32);
void Text_SetStringParam(u8 *, s32);

/* Runs the register: in check-in mode (+0x26 = 0) gives the touched free room to the guest and opens a
 * conversation; otherwise opens the room sheet. */
void CCheckInMenu_Update(O *menu) {
    s32 textResult;
    s32 endTime;
    Msg message;
    Dt date;
    u8 i;
    u16 x;
    u16 y;
    u8 roomId;
    u16 guestId;

    textResult = 1;
    if (menu->dirty != 0) {
        CCheckInMenu_DrawText(menu, &textResult);
    }
    if (gPad->trig & 1) {
        Sound_Play(0x160);
        menu->over->flags |= 1;
        menu->back->flags &= ~1;
        Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
        return;
    }
    if (!gStylus->touching) {
        return;
    }
    x = gStylus->x;
    y = gStylus->y;
    if (x > 0xd5 && x < 0xf5 && y > 0x9a && y < 0xba) {
        Sound_Play(0x160);
        menu->over->flags |= 1;
        menu->back->flags &= ~1;
        Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
        return;
    }
    for (i = 0; i < 5; i++) {
        if ((x > 0x2d && x < 0xa5) || (x > 4 && x < 0x34)) {
            if ((y > data_ov004_0214a7a8[i] && y < data_ov004_0214a7a8[i] + 0x10) ||
                (y > data_ov004_0214a798[i] - 0x10 && y < data_ov004_0214a798[i] + 0x10)) {
                if (menu->mode == 0) {
                    roomId = data_ov004_0214a7a0[i];
                    if (Npc_IsRoomVacant(gState->recs, roomId) != 0 && Hotel_IsRoomBuilt(gState->grp, roomId) != 0 &&
                        (State_GetFlag(gState, 0x15) != 0 || roomId != 0x14)) {
                        Sound_Play(0x159);
                        Npc_CheckIn(gState->recs, (u8) menu->sim->idx, data_ov004_0214a7a0[(u32) i]);
                        CInteractableNPC_ResetActions(menu->sim->f130, menu->sim);
                        Npc_GetStayEndTime(&endTime, &gState->recs[menu->sim->idx]);
                        Time_GetDate(&date, &endTime);
                        Text_SetStringParam(Text_GetString((u8) date.wd + 0x80), 1);
                        guestId        = menu->sim->idx;
                        message.s.c    = guestId;
                        message.s.w    = 0x58;
                        message.s.f0   = 0;
                        message.s.type = guestId + 0xa7;
                        message.s.a    = 0;
                        message.s.b    = 0;
                        message.s.f1   = 0;
                        message.s.f2   = 0;
                        Game_OpenMenu(gGame, 0xe, 1, gWorld->fF8, message.w[0], message.w[1]);
                        return;
                    }
                } else {
                    roomId = data_ov004_0214a7a0[i];
                    if (Hotel_IsRoomBuilt(gState->grp, roomId) != 0 && (roomId != 0x14 || State_GetFlag(gState, 0x15) != 0)) {
                        Sound_Play(0x159);
                        Game_OpenMenu(gGame, 0x2c, 1, data_ov004_0214a7a0[(u32) i], 0, 0);
                        return;
                    }
                }
                Sound_Play(0x160);
            }
        }
    }
}
