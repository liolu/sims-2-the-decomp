/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
typedef struct {
    s32 x;
    s32 y;
} Vec;

extern u8 CMooGooActor_vtable[];
extern u8 data_ov010_0215279c[];
extern u8 data_ov010_021526ac[];
extern u8 data_ov010_021526b4[];
void *Mem_New(s32, s32, s32);
void CActorSprite_Ctor(void *, s32);
void Mem_Set(void *, s32, s32);
void CActorSprite_SetPaletteSlot(void *, s32);
void CActorSprite_SetResource(void *, void *, ...);

/* Creates two animated icons (palette 0xC) over eliminated monkey arg1 and over its card; returns the first one,
 * which keeps the other at +0x74. */
void *CMooGooMonkey_CreateEliminationEffect(s32 arg0, s32 arg1) {
    s32 a1[2];
    s32 b1[2];
    s32 a2[2];
    s32 b2[2];
    void *effect;
    void *cardEffect;
    s32 posX;
    void *r0;
    s32 v;
    s32 t;

    effect = Mem_New(0xA4, 3, 4);
    if (effect != NULL) {
        CActorSprite_Ctor(effect, 4);
        *(u8 **) effect                              = CMooGooActor_vtable;
        ((CMooGooActor *) effect)->unk_74            = 0;
        ((CMooGooActor *) effect)->pos.x             = 0;
        ((CMooGooActor *) effect)->pos.y             = 0;
        ((CMooGooActor *) effect)->rot.y             = 0;
        ((CMooGooActor *) effect)->rot.z             = 0;
        ((CMooGooActor *) effect)->scale.x           = arg0;
        *((u8 *) &((CMooGooActor *) effect)->unk_9C) = 0;
        *((u8 *) &((CMooGooActor *) effect)->unk_9D) = 0;
        *((u8 *) &((CMooGooActor *) effect)->unk_9E) = 0;
        *((u8 *) &((CMooGooActor *) effect)->unk_9F) = 0;
        *((u8 *) &((CMooGooActor *) effect)->unk_A0) = 0;
        *((u8 *) &((CMooGooActor *) effect)->unk_A1) = 0;
        *((u8 *) &((CMooGooActor *) effect)->unk_A2) = 0;
        *((u8 *) &((CMooGooActor *) effect)->unk_A3) = 0;
        Mem_Set((u8 *) &((CMooGooActor *) effect)->pos.z, 0, 8);
        ((CMooGooActor *) effect)->flags &= ~1;
        ((CMooGooActor *) effect)->type = 0x12;
    }
    ((CMooGooActor *) effect)->velocity.y = (((CMooGooActor *) effect)->velocity.y & ~0xC00) | 0x400;
    CActorSprite_SetPaletteSlot(effect, 0xC);
    ((CMooGooActor *) effect)->flags |= 0x200011;
    t                               = data_ov010_0215279c[arg1 * 8];
    ((Vec *) a1)->y                 = 0x20000;
    posX                            = (t + 8) << 12;
    ((Vec *) a2)->y                 = 0x20000;
    ((Vec *) a1)->x                 = posX;
    ((Vec *) a2)->x                 = posX;
    ((CMooGooActor *) effect)->posX = posX;
    v                               = ((Vec *) a2)->y;
    ((CMooGooActor *) effect)->posY = v;
    CActorSprite_SetResource(effect, data_ov010_021526ac, v);
    cardEffect = Mem_New(0xA4, 3, 4);
    if (cardEffect != NULL) {
        CActorSprite_Ctor(cardEffect, 5);
        *(u8 **) cardEffect                              = CMooGooActor_vtable;
        ((CMooGooActor *) cardEffect)->unk_74            = 0;
        ((CMooGooActor *) cardEffect)->pos.x             = 0;
        ((CMooGooActor *) cardEffect)->pos.y             = 0;
        ((CMooGooActor *) cardEffect)->rot.y             = 0;
        ((CMooGooActor *) cardEffect)->rot.z             = 0;
        ((CMooGooActor *) cardEffect)->scale.x           = arg0;
        *((u8 *) &((CMooGooActor *) cardEffect)->unk_9C) = 0;
        *((u8 *) &((CMooGooActor *) cardEffect)->unk_9D) = 0;
        *((u8 *) &((CMooGooActor *) cardEffect)->unk_9E) = 0;
        *((u8 *) &((CMooGooActor *) cardEffect)->unk_9F) = 0;
        *((u8 *) &((CMooGooActor *) cardEffect)->unk_A0) = 0;
        *((u8 *) &((CMooGooActor *) cardEffect)->unk_A1) = 0;
        *((u8 *) &((CMooGooActor *) cardEffect)->unk_A2) = 0;
        *((u8 *) &((CMooGooActor *) cardEffect)->unk_A3) = 0;
        Mem_Set((u8 *) &((CMooGooActor *) cardEffect)->pos.z, 0, 8);
        ((CMooGooActor *) cardEffect)->flags &= ~1;
        ((CMooGooActor *) cardEffect)->type = 0x12;
    }
    ((CMooGooActor *) effect)->unk_74 = cardEffect;
    r0                                = ((CMooGooActor *) effect)->unk_74;
    *(s32 *) ((u8 *) r0 + 0x14)       = (*(s32 *) ((u8 *) r0 + 0x14) & ~0xC00) | 0x400;
    CActorSprite_SetPaletteSlot(((CMooGooActor *) effect)->unk_74, 0xC);
    r0 = ((CMooGooActor *) effect)->unk_74;
    *(s32 *) ((u8 *) r0 + 4) |= 0x200011;
    ((Vec *) b1)->y             = 0x58000;
    ((Vec *) b2)->y             = 0x58000;
    ((Vec *) b1)->x             = posX;
    ((Vec *) b2)->x             = posX;
    r0                          = ((CMooGooActor *) effect)->unk_74;
    *(s32 *) ((u8 *) r0 + 0x50) = posX;
    *(s32 *) ((u8 *) r0 + 0x54) = ((Vec *) b2)->y;
    CActorSprite_SetResource(((CMooGooActor *) effect)->unk_74, data_ov010_021526b4);
    return effect;
}
