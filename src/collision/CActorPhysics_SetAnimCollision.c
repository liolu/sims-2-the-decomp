/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CollisionAnim_Unload(void *, void *);
M2C_UNK CollisionAnim_CreateShapes(void *, void *);
s32 Collision_LoadTranslateFile(void *, u16);

typedef struct Func02014fccEntry {
    u8 unk_00[4];
    u16 unk_04;
} Func02014fccEntry;

typedef struct Func02014fccObj {
    u8 unk_00[0x68];
    u8 unk_68[4];
    Func02014fccEntry *unk_6C;
    u8 unk_70;
    u8 unk_71[5];
    u16 unk_76;
} Func02014fccObj;

/* Despite its name, loads the collision shapes linked to animation anim from the table at +0x6C. */
void CActorPhysics_SetAnimCollision(void *self, s32 anim) {
    Func02014fccObj *obj = self;
    u16 fileId;

    if (obj->unk_70 == 0) {
        return;
    }
    fileId = obj->unk_6C[anim].unk_04;
    if (fileId == obj->unk_76) {
        return;
    }
    CollisionAnim_Unload(obj->unk_68, obj);
    if (Collision_LoadTranslateFile(obj->unk_68, fileId) == 0) {
        return;
    }
    CollisionAnim_CreateShapes(obj->unk_68, obj);
}
