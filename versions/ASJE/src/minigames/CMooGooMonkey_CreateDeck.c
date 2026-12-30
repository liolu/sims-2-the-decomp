/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
typedef struct {
    s32 x;
    s32 y;
} Vec;

void *Mem_New(s32 a, s32 b, s32 c);
void CActorSprite_Ctor(void *o, s32 v);
void Mem_Set(void *p, s32 v, s32 n);
void CActorSprite_SetPaletteSlot(void *o, s32 v);
void CActorSprite_SetResource(void *o, void *d, ...);
extern u8 CMooGooActor_vtable;
extern u8 data_ov010_02152aec;
extern u8 data_ov010_02152a44;
extern u8 CMooGooMonkey_UpdateDeck;

/* Creates the draw pile in the top left corner (15, 30), made of two icons, with its dealing function; returns it
 * (the caller keeps it at +0x1B0). */
void *CMooGooMonkey_CreateDeck(void *self) {
    CMooGooActor *deck;
    u8 *deckShadow;
    u8 *obj;
    s32 a1[2];
    s32 b1[2];
    s32 a2[2];
    s32 b2[2];
    s32 v;
    s32 w;
    s32 x;

    deck = Mem_New(0xa4, 3, 4);
    if (deck != 0) {
        CActorSprite_Ctor(deck, 0);
        *(u32 *) (((u8 *) deck) + 0) = (u32) &CMooGooActor_vtable;
        deck->unk_74                 = 0;
        deck->pos.x                  = 0;
        deck->pos.y                  = 0;
        deck->rot.y                  = 0;
        deck->rot.z                  = 0;
        deck->scale.x                = (u32) self;
        deck->unk_9C                 = 0;
        deck->unk_9D                 = 0;
        deck->unk_9E                 = 0;
        deck->unk_9F                 = 0;
        deck->unk_A0                 = 0;
        deck->unk_A1                 = 0;
        deck->unk_A2                 = 0;
        deck->unk_A3                 = 0;
        Mem_Set((u8 *) &deck->pos.z, 0, 8);
        deck->flags &= ~1;
        deck->type = 0x12;
    }
    deck->velocity.y = ((u32) deck->velocity.y & ~0xc00) | 0x800;
    CActorSprite_SetPaletteSlot(deck, 0);
    deck->flags |= 0x200001;
    x               = 0x1e000;
    w               = 0xf000;
    ((Vec *) a1)->y = x;
    ((Vec *) a2)->y = x;
    ((Vec *) a1)->x = w;
    ((Vec *) a2)->x = w;
    deck->posX      = w;
    v               = ((Vec *) a2)->y;
    deck->posY      = v;
    CActorSprite_SetResource(deck, &data_ov010_02152aec, v);
    deck->pos.x = (u32) &CMooGooMonkey_UpdateDeck;
    deckShadow  = Mem_New(0xa4, 3, 4);
    if (deckShadow != 0) {
        CActorSprite_Ctor(deckShadow, 0);
        *(u32 *) (deckShadow + 0)              = (u32) &CMooGooActor_vtable;
        ((CMooGooActor *) deckShadow)->unk_74  = 0;
        ((CMooGooActor *) deckShadow)->pos.x   = 0;
        ((CMooGooActor *) deckShadow)->pos.y   = 0;
        ((CMooGooActor *) deckShadow)->rot.y   = 0;
        ((CMooGooActor *) deckShadow)->rot.z   = 0;
        ((CMooGooActor *) deckShadow)->scale.x = (u32) self;
        ((CMooGooActor *) deckShadow)->unk_9C  = 0;
        ((CMooGooActor *) deckShadow)->unk_9D  = 0;
        ((CMooGooActor *) deckShadow)->unk_9E  = 0;
        ((CMooGooActor *) deckShadow)->unk_9F  = 0;
        ((CMooGooActor *) deckShadow)->unk_A0  = 0;
        ((CMooGooActor *) deckShadow)->unk_A1  = 0;
        ((CMooGooActor *) deckShadow)->unk_A2  = 0;
        ((CMooGooActor *) deckShadow)->unk_A3  = 0;
        Mem_Set((u8 *) &((CMooGooActor *) deckShadow)->pos.z, 0, 8);
        ((CMooGooActor *) deckShadow)->flags &= ~1;
        ((CMooGooActor *) deckShadow)->type = 0x12;
    }
    *(u32 *) (((u8 *) deck) + 0x74) = (u32) deckShadow;
    deck->flags |= 0x200000;
    obj                   = deck->unk_74;
    *(u32 *) (obj + 0x14) = (*(u32 *) (obj + 0x14) & ~0xc00) | 0x400;
    CActorSprite_SetPaletteSlot(deck->unk_74, 0);
    x                     = 0x1e000;
    w                     = 0xf000;
    ((Vec *) b1)->y       = x;
    ((Vec *) b2)->y       = x;
    ((Vec *) b1)->x       = w;
    ((Vec *) b2)->x       = w;
    obj                   = deck->unk_74;
    *(u32 *) (obj + 0x50) = w;
    *(u32 *) (obj + 0x54) = ((Vec *) b2)->y;
    CActorSprite_SetResource(deck->unk_74, &data_ov010_02152a44);
    return deck;
}
