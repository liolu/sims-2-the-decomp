/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 id;
    u8 type;
    u8 pad;
} Ent;
typedef struct {
    u16 a;
    u16 b;
} P16;
typedef struct {
    u16 v;
} U16S;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} P8;
typedef struct {
    Ent *list;
    u8 count;
    u8 pad[3];
} Tbl;

void Npc_GetVoiceSound(void *, s32);
void Sound_Play(void);
void *ObjectDef_GetObject(s32);
void *ObjectDef_GetEntry(s32);
void *ObjectDef_GetNpc(s32);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, P16, P8, s32);
void CActorSprite_SetResource(void *, void *);
void Bg_ClearMapRect(s32, s32, s32, s32, s32);
void Text_SetLayer(U16S);
void Text_SetFont(s32, s32, s32);
void Text_SetFirstString(u8 *);
void Hotel_GetScore(void *);
void Text_SetSecondNumber(void);
void *Text_GetString(s32);
u16 Text_DrawLine(u16, s32, s32, void *, s32);
void *Npc_GetName(void *);
s32 Text_ExpandParams(void *, u8 *);
void Text_DrawWrapped(u16, s32, s32, s32, void *, s32);
void CScene_SpawnGroup(s32, s32);
void Screen_PushCurrent(s32);
void CScene_RunScript(s32, s32);
void Screen_PopCurrent(void);
void State_SetFlag(u8 *, s32, s32);

extern Tbl data_0211ec98[];
extern GameState *gState;
extern GameWorld *gWorld;
extern u16 data_ov015_0214a4bc;
extern P16 data_ov015_0214a4e0;
extern Tbl data_ov015_0214a4e4;

/* Shows the next line (+0x36) with the name and portrait of the speaker. At the end, spawns the group, runs the
 * script, sets flag +0x38 and returns 1. */
s32 CTextConversationMenu_ShowNextLine(CTextConversationMenu *self) {
    P16 singleEntry = data_ov015_0214a4e0;
    Tbl loc         = data_ov015_0214a4e4;
    P16 z16;
    P8 z8;
    u8 textBuffer[0x200];
    u8 *pb;
    u16 *ph;
    Tbl *conversation;
    s32 imageId;
    u32 textId;
    u32 speaker;
    u8 *record;
    void *speakerName;

    loc.list     = (Ent *) &singleEntry;
    conversation = &loc;
    if (self->singleLine == 0) {
        conversation = &data_0211ec98[self->conversationId];
    } else {
        singleEntry.a          = self->conversationId;
        *(u8 *) &singleEntry.b = self->npcId;
    }
    if (self->lineIndex == 0) {
        speaker = conversation->list[self->lineIndex].type;
        if (speaker < 0x3F) {
            Npc_GetVoiceSound((u8 *) gState + 0x21e4 + speaker * 0x2C, 0);
            Sound_Play();
        }
    }
    if (self->lineIndex < conversation->count) {
        imageId = self->lineIndex;
        textId  = conversation->list[imageId].id;
        if (self->onPhone == 0) {
            if (self->conversationId == 0xBC) {
                imageId = *(u16 *) ((u8 *) ObjectDef_GetObject(0x1B) + 0xA);
            } else {
                speaker = conversation->list[imageId].type;
                if (speaker == 0x40) {
                    imageId = *(u16 *) ((u8 *) ObjectDef_GetEntry(1) + 0xA);
                } else if (speaker == 0x3F) {
                    imageId = 0x1A5E;
                } else {
                    record                   = (u8 *) gState + 0x21e4 + speaker * 0x2C;
                    *(s32 *) (record + 0x14) = *(s32 *) (record + 0x14) | 1;
                    imageId = *(u16 *) ((u8 *) ObjectDef_GetNpc(conversation->list[self->lineIndex].type) + 0xA);
                }
            }
            pb    = (u8 *) &z8;
            pb[0] = 0;
            pb[1] = 0;
            pb[2] = 0;
            pb[3] = 0;
            ph    = (u16 *) &z16;
            ph[0] = 0;
            ph[1] = 0;
            Bg_LoadFile(2, imageId, 1, 0x50, 0x50, 0xB0, z16, z8, 0);
        } else {
            speaker = conversation->list[imageId].type;
            if (speaker == 0x40) {
                CActorSprite_SetResource(self->portrait, ObjectDef_GetEntry(1));
                record                = self->portrait;
                *(s32 *) (record + 4) = *(s32 *) (record + 4) | 1;
            } else if (speaker == 0x3F) {
                record                = self->portrait;
                *(s32 *) (record + 4) = *(s32 *) (record + 4) & ~1;
            } else {
                CActorSprite_SetResource(self->portrait, ObjectDef_GetNpc(speaker));
                record                = self->portrait;
                *(s32 *) (record + 4) = *(s32 *) (record + 4) | 1;
            }
        }
        Bg_ClearMapRect(0, 1, 1, 0x1A, 0x1E);
        Text_SetLayer(*(U16S *) &data_ov015_0214a4bc);
        Text_SetFont(3, 0, 0);
        Text_SetFirstString(gState->playerName);
        if (textId == 0x545) {
            Hotel_GetScore(gState->hotel);
            Text_SetSecondNumber();
        }
        if (self->conversationId == 0xBC) {
            self->unk_3A = Text_DrawLine(self->unk_3A, 0x50, 0xD, Text_GetString(0x792), 1);
        } else {
            speaker = conversation->list[self->lineIndex].type;
            if (speaker != 0x3F) {
                if (speaker == 0x40) {
                    speakerName = Text_GetString(0x141);
                } else {
                    speakerName = Npc_GetName((u8 *) gState + 0x21e4 + speaker * 0x2C);
                }
                self->unk_3A = Text_DrawLine(self->unk_3A, 0x50, 0xD, speakerName, 1);
            }
        }
        if (textId >= 0xA2D && textId <= 0xA35) {
            Text_ExpandParams(Text_GetString(textId), textBuffer);
            Text_DrawWrapped(self->unk_3A, 0xE, 0x28, 0x90, textBuffer, 0);
        } else {
            Text_DrawWrapped(self->unk_3A, 0xE, 0x28, 0x90, Text_GetString(textId), 0);
        }
        self->lineIndex = self->lineIndex + 1;
        return 0;
    }
    if (self->spawnGroup != 0) {
        CScene_SpawnGroup((s32) gWorld->scene, self->spawnGroup);
    }
    if (self->scriptId != 0) {
        Screen_PushCurrent(0);
        CScene_RunScript((s32) gWorld->scene, self->scriptId);
        Screen_PopCurrent();
    }
    if (self->doneFlag != 0x58) {
        State_SetFlag(((u8 *) gState), *(u16 *) (((u8 *) self) + 0x38), 1);
    }
    return 1;
}
