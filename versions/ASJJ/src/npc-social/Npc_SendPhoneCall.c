/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 slot[0x54];
    s32 count;
} Grp;

typedef struct {
    s32 kind;
    u8 id;
    u8 unk_05[3];
} Slot;

typedef struct {
    s32 unk_00[4];
    s32 state;
    u8 unk_14[4];
    u16 unk_18;
    u8 unk_1a[0x12];
} Ent;

typedef struct {
    Ent ent[0x39];
    u8 unk_9cc[0x9e4 - 0x9cc];
    Slot slots[5];
    u8 unk_a0c[0xd08 - 0xa0c];
    u8 unk_d08;
} W;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Clock;

typedef struct {
    u8 pad0[0x21e4];
    W w;
    u8 pad1[0x3030 - 0x21dc - sizeof(W)];
    u8 f3030[0x41f8 - 0x3030];
    Grp grps[6];
    u8 pad4408[0x47f0 - 0x4408];
    Clock clock;
} G;

typedef struct {
    u16 *lines;
    u8 unk_04[0x10];
} Tb14;

typedef struct {
    u16 v[67];
} List;

typedef void (*Fn)(s32, u8);

extern G *gState;
extern List data_0213236c;
extern Fn gPhoneCallEffects[];
extern Tb14 gNpcVoiceSounds[];

s32 Random_GetRange(s32, s32);
s32 Npc_PickRandomCaller(W *, s32);
s32 Hotel_GetScore(Grp *);
s32 Hotel_FindGuestRoom(s32);
void Hotel_RemoveObject(Grp *, s32, s32);
void Phone_ReceiveCall(void *, s32, s32, s32, void *, void *);

/* Sends the phone call textId (text id 0x853 and up) of NPC npcId: chooses the object or NPC mentioned, runs the
 * effect from table gPhoneCallEffects and uses the voice of mood mood. */
void Npc_SendPhoneCall(W *w, u8 npcId, s32 textId, u8 mood) {
    List list;
    s32 textArgs[4];
    u8 argFlags[4];
    s32 kind;
    s32 effectIndex;
    s32 voiceSound;
    G *game;
    Clock *date;

    textArgs[0] = 0;
    textArgs[1] = (u16) Random_GetRange(0x911, 0x918);
    textArgs[2] = Npc_PickRandomCaller(w, npcId) + 0x143;
    argFlags[0] = 0;
    argFlags[1] = 0;
    argFlags[2] = 0;
    argFlags[3] = 0;
    if (textArgs[2] == 0x182) {
        textArgs[2] = 0x158;
    }
    kind = textId;
    if (textId == 0x8ed || textId == 0x8ad || textId == 0x8cb || textId == 0x88f) {
        kind = 0x870;
    } else if (textId == 0x8ee || textId == 0x8ae || textId == 0x8cc || textId == 0x890) {
        kind = 0x871;
    } else if (textId == 0x8e1 || textId == 0x8a1 || textId == 0x8bf || textId == 0x883) {
        kind = 0x864;
    } else if (textId == 0x8ea || textId == 0x8aa || textId == 0x8c8 || textId == 0x88c) {
        kind = 0x86d;
    }
    textArgs[3] = Hotel_GetScore(gState->grps);
    argFlags[3] = 1;
    if (kind == 0x864) {
        textArgs[2] = Random_GetRange(0x189, 0x19e) - 0x186;
    } else if (kind == 0x86d || kind == 0x870) {
        u16 n;
        list = data_0213236c;
        n    = 0;
        while (list.v[n] != 0x1a1) {
            n++;
        }
        textArgs[2] = list.v[Random_GetRange(0, n - 1)] - 0x3b;
    } else if (kind == 0x871) {
        W *g;
        Slot *s;
        u8 i;
        s32 idx;
        s32 r;
        Grp *p;
        g = &gState->w;
        s = 0;
        for (i = 0; i < 5; i++) {
            if (npcId == g->slots[i].id) {
                s = &g->slots[i];
                break;
            }
        }
        idx = Hotel_FindGuestRoom(s->kind);
        if (gState->grps[idx].count > 0) {
            r           = Random_GetRange(0, gState->grps[idx].count - 1);
            p           = gState->grps;
            textArgs[2] = p[idx].slot[r * 4];
            Hotel_RemoveObject(p, idx, r);
        }
    }
    effectIndex = textId - 0x853;
    if (kind == 0x864) {
        gPhoneCallEffects[effectIndex](npcId, textArgs[2]);
        textArgs[2] += 0xa48;
    } else if (kind == 0x86d || kind == 0x870 || kind == 0x871) {
        gPhoneCallEffects[effectIndex](npcId, textArgs[2]);
        textArgs[2] += 0x1cf;
    } else {
        gPhoneCallEffects[effectIndex](npcId, textArgs[2] - 0x143);
    }
    game = gState;
    date = &game->clock;
    if (date->unk_04 == 9 && (u16) date->unk_08 == 0x13) {
        voiceSound = gNpcVoiceSounds[16].lines[mood + 4];
    } else {
        voiceSound = gNpcVoiceSounds[w->ent[npcId].unk_18].lines[mood + 4];
    }
    Phone_ReceiveCall(game->f3030, npcId, textId, voiceSound, textArgs, argFlags);
    w->unk_d08 = 1;
}
