/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern "C" {
void CActorSprite_SetResource(void *, s32);
void CActorSprite_Ctor(void *, s32);
void Mem_Set(void *, s32, s32);
void *Mem_New(s32, s32, s32);
void CActorSprite_SetPaletteSlot(void *, s32);
extern u8 data_ov010_02152c4c[];
extern u8 CMooGooActor_vtable[];

/* Creates the fruit icon of player player (0 coconut, 1 watermelon, 2 pineapple) inside the window announcing
 * their turn; returns the actor. */
void *CMooGooMonkey_CreateTurnFruit(void *self, u8 player) {
    volatile s32 tmp[4];
    u8 *o;
    s32 posX;
    s32 posY;

    o = (u8 *) Mem_New(0xA4, 3, 4);
    if (o != NULL) {
        CActorSprite_Ctor(o, 3);
        *(void **) o                 = (void *) CMooGooActor_vtable;
        ((CMooGooActor *) o)->unk_74 = 0;
        ((CMooGooActor *) o)->pos.x  = 0;
        ((CMooGooActor *) o)->pos.y  = 0;
        ((CMooGooActor *) o)->rot.y  = 0;
        ((CMooGooActor *) o)->rot.z  = 0;
        *(void **) (o + 0x90)        = self;
        ((CMooGooActor *) o)->unk_9C = 0;
        ((CMooGooActor *) o)->unk_9D = 0;
        ((CMooGooActor *) o)->unk_9E = 0;
        ((CMooGooActor *) o)->unk_9F = 0;
        ((CMooGooActor *) o)->unk_A0 = 0;
        ((CMooGooActor *) o)->unk_A1 = 0;
        ((CMooGooActor *) o)->unk_A2 = 0;
        ((CMooGooActor *) o)->unk_A3 = 0;
        Mem_Set((u8 *) &((CMooGooActor *) o)->pos.z, 0, 8);
        ((CMooGooActor *) o)->flags = ((CMooGooActor *) o)->flags & ~1;
        ((CMooGooActor *) o)->type  = 0x12;
    }
    *(u8 *) (o + 0x87)               = player;
    ((CMooGooActor *) o)->velocity.y = ((CMooGooActor *) o)->velocity.y & ~0xC00;
    if (*(u8 *) (o + 0x87) == 0) {
        CActorSprite_SetPaletteSlot(o, 8);
    } else {
        CActorSprite_SetPaletteSlot(o, 7);
    }
    posY                       = ((((CMooGooMonkey *) self)->windowY + 1) * 8 + 2) << 12;
    tmp[1]                     = posY;
    tmp[3]                     = posY;
    posX                       = (((CMooGooMonkey *) self)->windowX + 1) << 15;
    tmp[0]                     = posX;
    tmp[2]                     = posX;
    ((CMooGooActor *) o)->posX = posX;
    ((CMooGooActor *) o)->posY = tmp[3];
    CActorSprite_SetResource(o, *(s32 *) (data_ov010_02152c4c + player * 4));
    ((CMooGooActor *) o)->flags = ((CMooGooActor *) o)->flags | 0x200001;
    return o;
}
}
