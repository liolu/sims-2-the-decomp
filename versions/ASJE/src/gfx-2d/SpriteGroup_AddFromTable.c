/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02046944Fx {
    s32 v;
} Func02046944Fx;

typedef struct Func02046944Entry {
    u8 unk_00[8];
    s16 unk_08;
    s16 unk_0A;
    u8 unk_0C;
    u8 unk_0D;
} Func02046944Entry;

typedef struct Func02046944Obj {
    u8 unk_00[0x50];
    s32 unk_50;
    s32 unk_54;
} Func02046944Obj;

typedef struct Func02046944Mgr {
    Func02046944Obj **unk_00;
    u16 unk_04;
    u16 unk_06;
} Func02046944Mgr;

void *Mem_New(s32 size, s32 a, s32 b);
void *CActorSprite_CtorAlloc(void *p, s32 n);
void CActorSprite_SetPaletteSlot(void *p, s32 v);
void CActorSprite_SetResource(void *p, Func02046944Entry *e);
void CActorSprite_SetFrame(void *p, s32 v);

static inline void Func02046944Init(Func02046944Fx *p, s32 v) {
    p->v = v;
}

static inline s32 Func02046944Get(Func02046944Fx b) {
    return b.v;
}

/* Adds to group group the count sprites of table e: image, position +8/+0xA, frame +0xC, palette +0xD. */
void SpriteGroup_AddFromTable(Func02046944Mgr *group, Func02046944Entry *e, u32 count) {
    Func02046944Fx fxX;
    Func02046944Fx fxY;
    u32 i;
    s32 firstIndex;
    void *sprite;
    Func02046944Entry *entry;

    entry      = e;
    firstIndex = group->unk_06;
    for (i = 0; i < count; i++) {
        sprite = Mem_New(0x74, 0, 4);
        if (sprite != NULL) {
            sprite = CActorSprite_CtorAlloc(sprite, group->unk_06);
        }
        group->unk_00[firstIndex + i] = sprite;
        CActorSprite_SetPaletteSlot(group->unk_00[firstIndex + i], entry->unk_0D);
        CActorSprite_SetResource(group->unk_00[firstIndex + i], e + i);
        CActorSprite_SetFrame(group->unk_00[firstIndex + i], entry->unk_0C);
        Func02046944Init(&fxX, entry->unk_08 << 12);
        group->unk_00[firstIndex + i]->unk_50 = Func02046944Get(fxX);
        Func02046944Init(&fxY, entry->unk_0A << 12);
        group->unk_00[firstIndex + i]->unk_54 = Func02046944Get(fxY);
        group->unk_06++;
        entry++;
    }
}
