/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void *Mem_New(s32, s32, s32);
void CActorSprite_Ctor(void *, u16);
void Mem_Set(void *, s32, s32);
extern u8 CMooGooActor_vtable;
extern u8 data_ov010_0215279c;
typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} H4;
typedef struct {
    s32 x;
    s32 y;
} Vec;
extern H4 data_ov010_021528e0;
extern u8 CMooGooMonkey_OnMonkeyCardTouched;

/* Creates the card slot under monkey monkey (0 to 5), made of two icons, with its touch zone and touch handler. */
void *CMooGooMonkey_CreateMonkeyCard(s32 arg0, s32 monkey) {
    CMooGooActor *card;
    CMooGooActor *cardPart;
    s32 posX;
    s32 fra[2];
    H4 touchRect;
    s32 frb[6];
    u8 *o;
    H4 *ph;
    s32 v;
    s32 t;

    card = Mem_New(0xa4, 3, 4);
    if (card != NULL) {
        CActorSprite_Ctor(card, (u16) (monkey + 0x25));
        card->vtable  = &CMooGooActor_vtable;
        card->unk_74  = 0;
        card->pos.x   = 0;
        card->pos.y   = 0;
        card->rot.y   = 0;
        card->rot.z   = 0;
        card->scale.x = arg0;
        card->unk_9C  = 0;
        card->unk_9D  = 0;
        card->unk_9E  = 0;
        card->unk_9F  = 0;
        card->unk_A0  = 0;
        card->unk_A1  = 0;
        card->unk_A2  = 0;
        card->unk_A3  = 0;
        Mem_Set((u8 *) &card->pos.z, 0, 8);
        card->flags = card->flags & ~1;
        card->type  = 0x12;
    }
    card->velocity.y                  = (card->velocity.y & ~0xc00) | 0xc00;
    card->flags                       = card->flags | 0x200008;
    t                                 = (&data_ov010_0215279c)[monkey * 8];
    ((Vec *) &fra[0])->y              = 0x58000;
    posX                              = (t + 8) << 12;
    ((Vec *) &frb[2])->y              = 0x58000;
    ((Vec *) &fra[0])->x              = posX;
    ((Vec *) &frb[2])->x              = posX;
    card->posX                        = posX;
    v                                 = ((Vec *) &frb[2])->y;
    card->posY                        = v;
    *(void **) (((u8 *) card) + 0x7c) = &CMooGooMonkey_OnMonkeyCardTouched;
    touchRect                         = data_ov010_021528e0;
    touchRect.a                       = card->posX >> 12;
    touchRect.b                       = card->posY >> 12;
    *(H4 *) &card->scale.y            = touchRect;
    cardPart                          = Mem_New(0xa4, 3, 4);
    if (cardPart != NULL) {
        CActorSprite_Ctor(cardPart, (u16) (monkey + 0x25));
        cardPart->vtable  = &CMooGooActor_vtable;
        cardPart->unk_74  = 0;
        cardPart->pos.x   = 0;
        cardPart->pos.y   = 0;
        cardPart->rot.y   = 0;
        cardPart->rot.z   = 0;
        cardPart->scale.x = arg0;
        cardPart->unk_9C  = 0;
        cardPart->unk_9D  = 0;
        cardPart->unk_9E  = 0;
        cardPart->unk_9F  = 0;
        cardPart->unk_A0  = 0;
        cardPart->unk_A1  = 0;
        cardPart->unk_A2  = 0;
        cardPart->unk_A3  = 0;
        Mem_Set((u8 *) &cardPart->pos.z, 0, 8);
        cardPart->flags = cardPart->flags & ~1;
        cardPart->type  = 0x12;
    }
    *(u8 **) (((u8 *) card) + 0x74) = ((u8 *) cardPart);
    *(s32 *) (card->unk_74 + 4) |= 0x200000;
    *(s32 *) (card->unk_74 + 0x14) = (*(s32 *) (card->unk_74 + 0x14) & ~0xc00) | 0x800;
    ((Vec *) &frb[0])->y           = 0x58000;
    ((Vec *) &frb[4])->y           = 0x58000;
    ((Vec *) &frb[0])->x           = posX;
    ((Vec *) &frb[4])->x           = posX;
    o                              = card->unk_74;
    *(s32 *) (o + 0x50)            = posX;
    *(s32 *) (o + 0x54)            = ((Vec *) &frb[4])->y;
    return card;
}
