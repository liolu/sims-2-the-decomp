/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0201180cObj {
    /* 0x000 */ u8 unk_00[4];
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ u8 unk_08[2];
    /* 0x00A */ s16 unk_0A;
    /* 0x00C */ s16 unk_0C;
    /* 0x00E */ u8 unk_0E[0x13E];
    /* 0x14C */ u8 unk_14C[4];
} Func0201180cObj;

typedef struct Func0201180cMsg {
    /* 0x0 */ u16 *unk_00;
    /* 0x4 */ u16 unk_04;
    /* 0x6 */ u16 unk_06;
} Func0201180cMsg;

M2C_UNK CActorPhysics_SetCollisionAnims(void *, u16 *, u16);
M2C_UNK ModelAnim_Load(void *, u16, u16 *, u16);

/* Loads the model according to the actor's type and id, from the 8-byte tables gCharacterModels (characters),
 * gDoorModels (doors) and gObjectModels (objects). */
void CModelAnimActor_SetModel(void *self, s16 actorType, s16 actorId, void *modelEntry) {
    Func0201180cObj *actor = self;
    Func0201180cMsg *entry = modelEntry;
    u16 *animList;

    actor->unk_0C = actorType;
    actor->unk_0A = actorId;
    animList      = entry->unk_00;
    if (*animList == 0x135) {
        ModelAnim_Load(actor->unk_14C, entry->unk_04, NULL, 0U);
    } else {
        ModelAnim_Load(actor->unk_14C, entry->unk_04, animList, entry->unk_06);
    }
    CActorPhysics_SetCollisionAnims(actor, entry->unk_00, entry->unk_06);
    if (actorType == 3) {
        actor->unk_04 &= ~4;
    }
}
