/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0211e30c;

typedef struct {
    void *a;
    u8 *b;
} Ent;
typedef struct {
    Ent *tbl;
    u16 u4;
    u16 cnt;
} Grp;

typedef void *(*Cb)(void *, u16, u16);

void Screen_PushCurrent(s32);
void Screen_PopCurrent(void);

static inline void sub(u8 *o) {
    u16 idx;
    Grp *g;
    u16 i;
    u8 *p;
    u8 *r;
    if (*(u16 *) (o + 0x18) == 0) {
        return;
    }
    if (o[0x23] == 1) {
        return;
    }
    idx = 0xFFFF;
    if (o[0x23] == 0) {
        o[0x23] = 1;
        idx     = 0;
    }
    if (idx >= *(u16 *) (o + 0x18)) {
        return;
    }
    g = (Grp *) (*(u8 **) (o + 4)) + idx;
    for (i = 0; i < g->cnt; i++) {
        if (g->tbl[i].a != 0) {
            continue;
        }
        p = g->tbl[i].b;
        if (*(s32 *) (&data_0211e30c + p[6] * 4) == 0) {
            continue;
        }
        Screen_PushCurrent(0);
        g->tbl[i].a = ((Cb) (*(s32 *) (&data_0211e30c + p[6] * 4)))(p, g->u4 + 1, i + 1);
        Screen_PopCurrent();
        r = (u8 *) g->tbl[i].a;
        if (r != NULL) {
            r[8]                    = (u8) g->u4;
            ((u8 *) g->tbl[i].a)[9] = (u8) i;
        }
    }
}

/* On entering a room, spawns the first group of the common set, then that of the mission set. */
void RoomScripts_SpawnStartGroups(u8 *roomScripts) {
    sub(*(u8 **) (roomScripts + 4));
    sub(*(u8 **) (roomScripts + 4) + 0x24);
}
