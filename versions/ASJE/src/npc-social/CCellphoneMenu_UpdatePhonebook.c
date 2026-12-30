/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 total;
    s32 in;
    s32 out;
    u8 flag;
} Money;

typedef struct {
    u8 id;
    u8 pad1[3];
} Item;

typedef struct {
    Item items[21];
    s32 count;
} Room;

typedef struct {
    u8 pad0[0x26];
    u8 f26;
    u8 f27;
    u8 pad28[0x88 - 0x28];
    u8 state;
    s8 f89;
    s8 f8a;
    u8 f8b;
    u8 pad8c[2];
    u8 f8e;
    u8 f8f;
    u8 f90;
    u8 pad91[0x861 - 0x91];
    u8 redraw;
    u16 f862;
    u16 f864;
    u8 f866;
    u8 pad867;
    s32 f868;
    u8 f86c;
    u8 f86d;
    u8 f86e;
    u8 pad86f;
    s32 f870;
} Obj;

extern u8 *gState;
extern s32 data_0213e2f0;
extern u8 data_02131ddc[];
extern u8 data_02131de0[];

u16 Dust_CountAll(void *);
u16 Ick_Count(void *);
void Text_SetFont(s32, s32, s32);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
u8 *Text_GetString(s32);
void sprintf(u8 *, u8 *, ...);
void Text_SetStringParam(u8 *, s32);
s32 State_GetFlag(u8 *, s32);

static inline void AddMoney(Money *m, s32 n) {
    m->total += n;
    if (m->total > 999999) {
        m->total = 999999;
    } else if (m->total < 0) {
        m->total = 0;
    }
    if (n > 0) {
        m->flag = 1;
        m->in += n;
        if (m->in > 999999 || m->in < 0) {
            m->in = 999999;
        }
    } else {
        m->out -= n;
        if (m->out > 999999 || m->out < 0) {
            m->out = 999999;
        }
    }
}

/* Page 5: call a friend, the maid, or make a prank call. Cleaning costs 10 per dirt pile and 10 to 50 per damaged
 * object; it is paid, then noted by bit 0x100 of State+0. */
void CCellphoneMenu_UpdatePhonebook(Obj *self, s32 *y, u8 *buf) {
    s32 cleaningCost;
    s32 i;
    s32 j;
    Room *room;
    u8 costText[36];

    cleaningCost = Dust_CountAll(gState + 0x4530) * 10;
    cleaningCost += Ick_Count(gState + 0x45e4) * 10;
    room = (Room *) ((GameState *) gState)->hotel;
    for (i = 0; i < 6; i++, room++) {
        for (j = 0; j < room->count; j++) {
            switch (room->items[j].id) {
                case 0x6b:
                case 0x6d:
                case 0x6f:
                case 0x71:
                case 0x73:
                case 0x75:
                case 0x77:
                case 0x79:
                case 0x7b:
                case 0x7d:
                case 0x7f:
                case 0xba:
                case 0xbc:
                case 0xbe:
                case 0xc0:
                case 0xc2:
                case 0xc4:
                case 0xc6:
                case 0xc8:
                case 0xca:
                case 0xcc:
                case 0xce:
                case 0xd0:
                case 0xd2:
                case 0xd4:
                case 0xd6:
                case 0xd8:
                case 0xda:
                case 0xdc:
                case 0xde:
                case 0xe0:
                case 0xe2:
                case 0xe4:
                case 0xe6:
                case 0xe8:
                    cleaningCost += 25;
                    break;
                case 6:
                case 9:
                    cleaningCost += 10;
                    break;
                case 7:
                case 10:
                    cleaningCost += 25;
                    break;
                case 8:
                case 11:
                    cleaningCost += 50;
                    break;
            }
        }
    }
    if (**(u32 *volatile *) &gState & 0x100) {
        cleaningCost = 0;
    }
    if (cleaningCost != data_0213e2f0) {
        data_0213e2f0 = cleaningCost;
        self->redraw  = 1;
    }
    if (self->redraw != 0) {
        if (self->f89 == 0) {
            Text_SetFont(6, 0, -1);
        } else {
            Text_SetFont(5, 0, -1);
        }
        sprintf(buf, data_02131ddc, Text_GetString(0x81c));
        *y = Text_DrawLine(*y, 0x80, (0 - self->f8a) * 0x14 + 0x2e, buf, 1);
        if (self->f89 == 1) {
            Text_SetFont(6, 0, -1);
        } else {
            Text_SetFont(5, 0, -1);
        }
        sprintf(costText, data_02131de0, data_0213e2f0);
        Text_SetStringParam(costText, 0);
        sprintf(buf, data_02131ddc, Text_GetString(0x81d));
        *y = Text_DrawLine(*y, 0x80, (1 - self->f8a) * 0x14 + 0x2e, buf, 1);
        if (self->f89 == 2) {
            Text_SetFont(6, 0, -1);
        } else {
            Text_SetFont(5, 0, -1);
        }
        sprintf(buf, data_02131ddc, Text_GetString(0x81e));
        *y = Text_DrawLine(*y, 0x80, (2 - self->f8a) * 0x14 + 0x2e, buf, 1);
        if (self->f89 == 3) {
            Text_SetFont(6, 0, -1);
        } else {
            Text_SetFont(5, 0, -1);
        }
        sprintf(buf, data_02131ddc, Text_GetString(0x816));
        *y = Text_DrawLine(*y, 0x80, (3 - self->f8a) * 0x14 + 0x2e, buf, 1);
        if (self->f89 > 0) {
            self->f26 = 1;
        } else {
            self->f26 = 0;
        }
        if (self->f89 < 3) {
            self->f27 = 1;
        } else {
            self->f27 = 0;
        }
    }
    if (self->f90 != 0) {
        if (self->f89 == 3) {
            self->state = 0;
        } else if (self->f89 == 1) {
            self->state = 6;
            if (State_GetFlag(gState, 7) == 0) {
                self->f862 = 0x822;
            } else if (data_0213e2f0 == 0) {
                self->f862 = 0x821;
            } else if (((Money *) &((GameState *) gState)->money)->total >= data_0213e2f0) {
                AddMoney((Money *) &((GameState *) gState)->money, -data_0213e2f0);
                *(u32 *) gState |= 0x100;
                self->f862 = 0x81f;
            } else {
                self->f862 = 0x820;
            }
        } else {
            self->state = 7;
            self->f86c  = 0;
            self->f86d  = 0;
            self->f86e  = 0;
            self->f870  = 0x3f;
            if (self->f89 == 0) {
                self->f866 = 0;
            } else {
                self->f866 = 1;
            }
        }
    }
    if (self->f8e != 0) {
        self->f89++;
        if (self->f89 >= 4) {
            self->f89 = 3;
        }
        if (self->f89 > self->f8a + 3) {
            self->f8a++;
        }
        return;
    }
    if (self->f8f == 0) {
        return;
    }
    self->f89--;
    if (self->f89 >= 4 || self->f89 < 0) {
        self->f89 = 0;
    }
    if (self->f89 < self->f8a) {
        self->f8a--;
    }
}
