/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    void *vt;
    s32 id;
} Node;

typedef struct {
    u32 flags;
    s32 a[2];
    u8 o0c[0xc];
    u8 o18[0x216c - 0x18];
    s32 f2164;
    s32 f2168;
    s32 f216c;
    s32 f2170;
    u8 pad2174[0x21b0 - 0x2174];
    s32 f21b0;
    s32 f21b4;
    u8 pad21b8[0x21d0 - 0x21b8];
    s32 f21d0;
    u8 pad21d4[4];
    u8 f21d8;
    u8 f21d9;
    u8 pad21da[2];
    u8 o21dc[0x2f60 - 0x21dc];
    s32 f2f60;
    s32 f2f64;
    s32 f2f68;
    u8 f2f6c;
    u8 pad2f6d[3];
    s32 f2f70;
    s32 f2f74;
    u8 o2f78[0x2fa4 - 0x2f78];
    u8 o2fa4[0x3030 - 0x2fa4];
    u8 o3030[0x41dc - 0x3030];
    s32 f41dc;
    u8 pad41e0[4];
    s32 f41e4;
    s32 f41e8;
    u16 f41ec;
    u16 f41ee;
    u8 pad41f0[0x4408 - 0x41f0];
    s32 f4408[2];
    s32 f4410[2];
    s32 f4418[33];
    u8 pad449c[0x44c4 - 0x449c];
    s32 f44c4;
    u8 pad44c8[4];
    s32 f44cc;
    u8 pad44d0[4];
    s32 f44d4;
    u8 pad44d8[0x4530 - 0x44d8];
    u8 o4530[0x4620 - 0x4530];
    u8 o4620[0x4648 - 0x4620];
    u8 o4648[0x4670 - 0x4648];
    Node *n[3];
    u8 pad467c[0x479c - 0x467c];
    s32 f479c;
    u8 pad47a0[0x47ac - 0x47a0];
    u8 o47ac[0x47c4 - 0x47ac];
    s32 f47c4;
    u8 pad47c8[0x47d0 - 0x47c8];
    u16 f47d0;
    u8 pad47d2[2];
    u8 o47d4[0x47f0 - 0x47d4];
    u8 o47f0[0x480c - 0x47f0];
    s32 f480c;
    s32 f4810;
    s32 f4814[3];
} Game;

extern s32 gAspirationSanityMax;
extern s32 data_0213e21c;
extern Game *gState;
extern u8 data_02131a50[];
extern u8 CToolVacuum_vtable[];
extern u8 CToolWatergun_vtable[];
extern u8 CToolDetector_vtable[];

void *Clothing_Ctor(void *);
void *Player_Ctor(void *);
void Sanity_Init(void *);
void *Npc_TableCtor(void *);
void Goal_Ctor(void *);
void Npc_ConversationTableCtor(void *);
void Phone_Ctor(void *);
void Dust_Ctor(void *);
void Fire_Ctor(void *);
void Weather_Ctor(void *);
void Time_DateTimeCtor(void *);
void Mem_Set(void *, s32, s32);
void CActorHero_InitDefaultLook(s32, void *);
void *Mem_New(s32, s32, s32);

/* Builds the game state and stores it in gState: clears all blocks, gives the default Sim 0x39 and creates the
 * vacuum, water gun and detector tools. */
Game *State_Ctor(Game *g) {
    s32 i;
    s32 fullSanity;
    s32 *buildEnd;
    Node *tool;

    g->flags = 0;
    for (i = 0; i < 2; i++) {
        g->a[i] = 0;
    }
    Clothing_Ctor(g->o0c);
    Player_Ctor(g->o18);
    fullSanity = gAspirationSanityMax << 12;
    g->f2164   = fullSanity;
    g->f2168   = fullSanity;
    g->f216c   = 0;
    g->f2170   = 0;
    g->f21b0   = 0;
    g->f21b4   = -1;
    g->f21d0   = -1;
    g->f21d8   = 0;
    g->f21d9   = 0;
    Sanity_Init(&g->f2164);
    Npc_TableCtor(g->o21dc);
    g->f2f60 = 0;
    g->f2f64 = 0;
    g->f2f68 = 0;
    g->f2f6c = 0;
    g->f2f70 = 0;
    g->f2f74 = 0;
    Goal_Ctor(g->o2f78);
    Npc_ConversationTableCtor(g->o2fa4);
    Phone_Ctor(g->o3030);
    g->f41dc = data_0213e21c;
    g->f41e4 = 0x80000000;
    g->f41e8 = 0x80000000;
    g->f41ec = 0;
    g->f41ee = 0;
    for (i = 0; i < 2; i++) {
        g->f4408[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        g->f4410[i] = 0;
    }
    buildEnd = g->f4418;
    do {
        *buildEnd = 0x80000000;
    } while (++buildEnd != &g->f4418[33]);
    g->f44c4 = 0x80000000;
    g->f44cc = 0x80000000;
    g->f44d4 = 0x80000000;
    Dust_Ctor(g->o4530);
    Fire_Ctor(g->o4620);
    Weather_Ctor(g->o4648);
    g->f479c = 0;
    g->f47c4 = 0x80000000;
    Time_DateTimeCtor(g->o47d4);
    Time_DateTimeCtor(g->o47f0);
    g->f480c = 0x80000000;
    g->f4810 = 0x80000000;
    for (i = 0; i < 3; i++) {
        g->f4814[i] = 0;
    }
    gState = g;
    Mem_Set(g->o47ac, 0, 0x28);
    g->f47d0 = 0x39;
    CActorHero_InitDefaultLook(0x39, g->o47ac);
    g->flags |= 1;
    tool = Mem_New(8, 3, 4);
    if (tool != NULL) {
        tool->vt = data_02131a50;
        tool->id = 0;
        tool->vt = CToolVacuum_vtable;
    }
    g->n[0] = tool;
    tool    = Mem_New(8, 3, 4);
    if (tool != NULL) {
        tool->vt = data_02131a50;
        tool->id = 1;
        tool->vt = CToolWatergun_vtable;
    }
    g->n[1] = tool;
    tool    = Mem_New(8, 3, 4);
    if (tool != NULL) {
        tool->vt = data_02131a50;
        tool->id = 2;
        tool->vt = CToolDetector_vtable;
    }
    g->n[2]  = tool;
    g->f4810 = 0x80000000;
    return g;
}
