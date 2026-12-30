/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct Ent {
    s32 unk_00;
    s32 unk_04;
    u8 unk_08[0x8];
    s32 state;
    u8 unk_14[0x4];
    u16 unk_18;
    u8 type;
    u8 unk_1B;
    s8 unk_1C;
    u8 unk_1D[0x7];
    s32 unk_24;
    u8 unk_28[0x4];
} Ent;

typedef struct Act {
    u32 id;
    u16 target;
    u8 unk_06[0x3];
    u8 active;
    u8 unk_0A[0x42];
} Act;

typedef struct W {
    Ent ent[0x37];
    u8 unk_974[0x10];
    s32 unk_984;
    u8 unk_988[0xB0];
    Act act[10];
} W;

typedef struct Room {
    u8 unk_000[0x300];
    u8 flags;
    u8 unk_301;
} Room;

typedef struct Tb14 {
    u8 unk_00[0x8];
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
    u8 unk_0B[0x9];
} Tb14;

typedef struct G580 {
    u8 unk_000[0xF4];
    s32 unk_F4;
    u8 *unk_F8;
} G580;

s32 Random_Chance(s32);
s32 Random_GetRange(s32, s32);
s32 Card_HasPage(s32, s32, s32, s32);
s32 Hotel_GetScore(u8 *);
s32 Hotel_IsRoomBuilt(u8 *, s32);
void Npc_SendPhoneCall(W *, u8, s32, u8);
u8 Npc_PickRandomGuest(W *, s32);

extern s32 data_0211fd3c[];
extern s32 data_0211fd88[];
extern s32 data_0211fdd4[];
extern s32 data_0211fe2c[];
extern s32 data_0211fe84[];
extern Tb14 gNpcVoiceSounds[];
extern s8 data_02132404[];
extern u8 gLoadSave[];
extern s32 gCardPages;
extern u8 *gState;
extern G580 *gWorld;
extern Room gPaintings[];

/* Makes NPC npcId phone: a guest according to the mood (text ranges 0x853 to 0x8F1), a resident or visitor from
 * lists, a stranger about the hotel score (0x901 to 0x905). */
void Npc_MakeRandomCall(W *table, u8 npcId) {
    u8 i;
    u8 mood;
    u8 tries;
    u8 tries2;
    s32 accepted;
    u32 textId;
    Act *a;
    Ent *record;

    if (table->ent[0].unk_04 == gWorld->unk_F4) {
        return;
    }
    if (table->ent[npcId].unk_24 != 0) {
        return;
    }
    for (i = 0; i < 10; i++) {
        if (table->act[i].active != 0 && npcId == table->act[i].target) {
            if (table->act[i].id != 0x868) {
                if (table->act[i].id == 0x8B6) {
                    u8 o = Npc_PickRandomGuest(table, npcId);
                    if (o == 0x3F) {
                        o = 0x2D;
                    }
                    Npc_SendPhoneCall(table, o, 0x8F2, table->ent[o].type);
                    return;
                }
            } else {
                s32 r = 0x8F7;
                u8 t  = table->ent[npcId].type;
                if (Random_Chance(0x32) != 0) {
                    r = 0x8FC;
                }
                Npc_SendPhoneCall(table, npcId, r, t);
                return;
            }
        }
    }

    if (table->ent[npcId].state == 5) {
        record   = &table->ent[(u32) npcId];
        mood     = table->ent[npcId].type;
        tries    = 0;
        accepted = 0;
        textId   = 0x70F;
        while (tries < 5 && accepted == 0) {
            u8 *today;
            accepted = 1;
            tries++;
            today = ((GameState *) gState)->date;
            if (*(s32 *) (today + 4) == 9 && (u16) * (s32 *) (today + 8) == 0x13 && Random_Chance(0x32) != 0) {
                if (mood == 1) {
                    textId = Random_Chance(0x32) != 0 ? 0x8A7 : 0x8A3;
                } else if (mood == 3) {
                    textId = Random_Chance(0x32) != 0 ? 0x889 : 0x885;
                } else if (mood == 4) {
                    textId = Random_Chance(0x32) != 0 ? 0x8C5 : 0x8C1;
                } else if (mood == 2) {
                    textId = Random_Chance(0x32) != 0 ? 0x8E7 : 0x8E3;
                } else {
                    textId = Random_Chance(0x32) != 0 ? 0x86A : 0x866;
                }
            }
            if (textId == 0x70F) {
                if (mood == 1) {
                    textId = Random_GetRange(0x894, 0x8B1);
                } else if (mood == 3) {
                    textId = Random_GetRange(0x875, 0x893);
                } else if (mood == 4) {
                    textId = Random_GetRange(0x8B2, 0x8CF);
                } else if (mood == 2) {
                    textId = Random_GetRange(0x8D0, 0x8F1);
                } else {
                    textId = Random_GetRange(0x853, 0x874);
                }
            }
            switch (textId) {
                case 0x895:
                    accepted = 0;
                    break;
                case 0x87F: {
                    s32 flag = 1;
                    Tb14 *t;
                    u8 voiceByte8;
                    u8 voiceByteA;
                    u16 heroId = *(u16 *) (gWorld->unk_F8 + 0xA);
                    if (heroId == 0x3A || heroId == 0x3C) {
                        flag = 0;
                    }
                    t          = &gNpcVoiceSounds[record->unk_18];
                    voiceByteA = t->unk_0A;
                    voiceByte8 = t->unk_08;
                    if (flag == voiceByte8 || voiceByteA == 0xFF) {
                        flag = 0;
                    } else {
                        flag = 1;
                    }
                    if (flag == 0) {
                        accepted = 0;
                    } else {
                        accepted = 1;
                    }
                    break;
                }
                case 0x87E:
                case 0x897:
                case 0x89B:
                case 0x8B9:
                    if (record->unk_1C > 0) {
                        accepted = 0;
                    } else {
                        accepted = 1;
                    }
                    break;
                case 0x858:
                case 0x87A:
                case 0x8D5:
                    accepted = 0;
                    for (i = 0; i < 6; i++) {
                        if (gPaintings[i].flags & 1) {
                            accepted = 1;
                            break;
                        }
                    }
                    break;
                case 0x859:
                    if (!(*(u32 *) gState & 8)) {
                        accepted = 0;
                    }
                    break;
                case 0x863:
                case 0x882:
                case 0x8A0:
                case 0x8BE:
                case 0x8E0:
                    if (table->unk_984 != 3) {
                        accepted = 0;
                    }
                    break;
                case 0x865:
                case 0x884:
                case 0x8A2:
                case 0x8C0:
                case 0x8E2:
                    if (Hotel_IsRoomBuilt(((GameState *) gState)->hotel, 0x10) == 0 &&
                        Hotel_IsRoomBuilt(((GameState *) gState)->hotel, 0x1A) == 0) {
                        accepted = 0;
                    }
                    break;
                case 0x857:
                case 0x879:
                case 0x8D4:
                    break;
            }
        }
        if (accepted == 0) {
            return;
        }
        Npc_SendPhoneCall(table, (u8) table->ent[npcId].unk_18, textId, mood);
    } else if (table->ent[npcId].state == 3 || table->ent[npcId].state == 10) {
        u8 mood2;
        u32 textId2;
        tries2   = 0;
        accepted = 0;
        mood2    = table->ent[npcId].type;
        while (tries2 < 5 && accepted == 0) {
            s32 found;
            tries2++;
            if (mood2 == 2) {
                textId2 = data_0211fe84[Random_GetRange(0, 0x16)];
            } else if (mood2 == 4) {
                textId2 = data_0211fd88[Random_GetRange(0, 0x13)];
            } else if (mood2 == 1) {
                textId2 = data_0211fd3c[Random_GetRange(0, 0x13)];
            } else if (mood2 == 3) {
                textId2 = data_0211fdd4[Random_GetRange(0, 0x16)];
            } else {
                textId2 = data_0211fe2c[Random_GetRange(0, 0x16)];
            }
            for (i = 0; i < 10; i++) {
                if (table->act[i].active != 0 && npcId == table->act[i].target) {
                    switch (table->act[i].id) {
                        case 0x855:
                        case 0x859:
                        case 0x85A:
                        case 0x862:
                        case 0x863:
                        case 0x864:
                        case 0x865:
                        case 0x867:
                        case 0x868:
                        case 0x86C:
                        case 0x86D:
                        case 0x870:
                        case 0x871:
                        case 0x877:
                        case 0x87B:
                        case 0x87C:
                        case 0x87E:
                        case 0x881:
                        case 0x882:
                        case 0x883:
                        case 0x884:
                        case 0x886:
                        case 0x887:
                        case 0x88B:
                        case 0x88C:
                        case 0x88F:
                        case 0x890:
                        case 0x895:
                        case 0x89C:
                        case 0x89F:
                        case 0x8A0:
                        case 0x8A1:
                        case 0x8A2:
                        case 0x8A4:
                        case 0x8A5:
                        case 0x8A9:
                        case 0x8AA:
                        case 0x8AD:
                        case 0x8AE:
                        case 0x8B5:
                        case 0x8B6:
                        case 0x8B7:
                        case 0x8B8:
                        case 0x8BD:
                        case 0x8BE:
                        case 0x8BF:
                        case 0x8C0:
                        case 0x8C2:
                        case 0x8C3:
                        case 0x8C7:
                        case 0x8C8:
                        case 0x8D2:
                        case 0x8D7:
                        case 0x8DF:
                        case 0x8E0:
                        case 0x8E1:
                        case 0x8E2:
                        case 0x8E4:
                        case 0x8E5:
                        case 0x8E9:
                        case 0x8EA:
                        case 0xA19:
                            found = 1;
                            goto done1;
                    }
                }
            }
            found = 0;
        done1:
            if (found) {
                accepted = 0;
                continue;
            }
            for (i = 0; i < 10; i++) {
                if (table->act[i].active != 0 && textId2 == table->act[i].id) {
                    found = 1;
                    goto done2;
                }
            }
            found = 0;
        done2:
            if (found) {
                accepted = 0;
                continue;
            }
            switch (textId2) {
                case 0x858:
                case 0x87A:
                case 0x8D5: {
                    s32 j;
                    Room *r  = gPaintings;
                    accepted = 0;
                    for (j = 0; j < 5; r++, j++) {
                        if (r->flags & 1) {
                            accepted = 1;
                            break;
                        }
                    }
                    break;
                }
                case 0x857:
                case 0x879:
                case 0x8D4:
                    if (*(s32 *) (gLoadSave + 0xA4) != -1 &&
                        Card_HasPage(gCardPages, 2, *(s32 *) (gLoadSave + 0xA4), 0) == 0 &&
                        Card_HasPage(gCardPages, 2, *(s32 *) (gLoadSave + 0xA4), 1) == 0 &&
                        Card_HasPage(gCardPages, 2, *(s32 *) (gLoadSave + 0xA4), 2) == 0) {
                        accepted = 0;
                    }
                    break;
                case 0x859:
                    if (!(*(u32 *) gState & 8) || gWorld->unk_F4 == 9) {
                        accepted = 0;
                    }
                    break;
                case 0x863:
                case 0x882:
                case 0x8A0:
                case 0x8BE:
                case 0x8E0:
                    if (table->unk_984 != 3) {
                        accepted = 0;
                    }
                    break;
                case 0x865:
                case 0x884:
                case 0x8A2:
                case 0x8C0:
                case 0x8E2:
                    if (Hotel_IsRoomBuilt(((GameState *) gState)->hotel, 0x10) == 0 &&
                        Hotel_IsRoomBuilt(((GameState *) gState)->hotel, 0x1A) == 0) {
                        accepted = 0;
                    }
                    break;
            }
        }
        if (accepted == 0) {
            return;
        }
        Npc_SendPhoneCall(table, (u8) table->ent[npcId].unk_18, textId2, mood2);
    } else if (table->ent[npcId].state == 0) {
        if (Hotel_GetScore(((GameState *) gState)->hotel) >= data_02132404[npcId * 0x14]) {
            return;
        }
        textId = Random_GetRange(0x901, 0x905);
        record = &table->ent[(u32) npcId];
        Npc_SendPhoneCall(table, (u8) record->unk_18, textId, record->type);
    }
}
