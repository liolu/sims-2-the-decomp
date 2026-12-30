/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 CActorCharacter_vtable;
extern u8 *gState;
extern GameWorld *gWorld;
extern u8 gCharacterModels;

void CModelAnimActor_Ctor(u8 *);
void Bubble_Ctor(u8 *);
void CListManager_SetBlockSize(u8 *, s32);
void CModelAnimActor_SetModel(u8 *, s32, s32, void *);
void CObjBgCollision_AddShape(u8 *, s32, s32);
u8 *CObjBgCollision_GetMainShape(u8 *);
void CActorCharacter_InitBehaviour(u8 *);

/* CActorCharacter constructor, characterId = character id: creates the model, the collision cylinder, the
 * 10-controller manager and the behaviour. */
u8 *CActorCharacter_Ctor(CActorCharacter *self, s32 characterId) {
    volatile s32 deadStore[6];
    s32 modelKind;
    CShape *mainShape;

    CModelAnimActor_Ctor(((u8 *) self));
    self->vtable = &CActorCharacter_vtable;
    Bubble_Ctor((u8 *) self + 0x214);
    CListManager_SetBlockSize((u8 *) self + 0xE0, 0xA);
    self->classLevel = 4;
    modelKind        = 2;
    if (characterId >= 0x39 && characterId <= 0x3E) {
        modelKind = 1;
    } else {
        *(u8 **) (gState + characterId * 0x2C + 0x2200) = ((u8 *) self);
    }
    CModelAnimActor_SetModel(((u8 *) self), modelKind, (u16) characterId, &gCharacterModels + (characterId << 3));
    if (characterId != 0x35 && characterId != 0x36) {
        CObjBgCollision_AddShape((u8 *) self + 0x24, 3, -1);
        ((u8 *) mainShape) = CObjBgCollision_GetMainShape(((u8 *) self) + 0x24);
        if (characterId == 0x34 || (characterId == 0x17 && (u32) (gWorld->roomId - 0x16) <= 1)) {
            deadStore[0]      = 0x6000;
            deadStore[3]      = 0x6000;
            mainShape->unk_1C = 0x6000;
            self->flags       = self->flags | 0x40000;
        } else {
            deadStore[1]      = 0x2000;
            deadStore[4]      = 0x2000;
            mainShape->unk_1C = 0x2000;
        }
        deadStore[2]      = 0x4000;
        deadStore[5]      = 0x4000;
        mainShape->unk_18 = 0x4000;
        mainShape->kind   = 0;
        mainShape->unk_16 = 0x40;
    }
    if (characterId == 0x37) {
        self->flags = self->flags | 0x40100;
    }
    CActorCharacter_InitBehaviour(((u8 *) self));
    return ((u8 *) self);
}
