/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 x;
    s32 y;
} V2;

extern void *Mem_New(s32, s32, s32);
extern void CActorSprite_Ctor(void *, s32);
extern void Mem_Set(void *, s32, s32);
extern void CActorSprite_SetPaletteSlot(void *, s32);
extern void CActorSprite_SetResource(void *, void *, s32);
extern u8 CMooGooActor_vtable[];
extern u8 data_ov010_0215279c[];
extern u8 gMooGooRainbowImage[];
extern void CMooGooMonkey_UpdateShuffleEffect();

/* Creates the Rainbow Gibbon visual effect over the card of monkey monkey (image gMooGooRainbowImage, palette
 * 0xB), lasting 40 frames. */
void *CMooGooMonkey_CreateShuffleEffect(void *self, s32 monkey) {
    u8 *effect;
    V2 position;
    V2 b;
    s32 t3;
    s32 v;
    s32 k;

    effect = (u8 *) Mem_New(0xA4, 3, 4);
    if (effect != NULL) {
        CActorSprite_Ctor(effect, 6);
        *(void **) effect                  = CMooGooActor_vtable;
        ((CMooGooActor *) effect)->unk_74  = 0;
        ((CMooGooActor *) effect)->pos.x   = 0;
        ((CMooGooActor *) effect)->pos.y   = 0;
        ((CMooGooActor *) effect)->rot.y   = 0;
        ((CMooGooActor *) effect)->rot.z   = 0;
        ((CMooGooActor *) effect)->scale.x = (s32) self;
        ((CMooGooActor *) effect)->unk_9C  = 0;
        ((CMooGooActor *) effect)->unk_9D  = 0;
        ((CMooGooActor *) effect)->unk_9E  = 0;
        ((CMooGooActor *) effect)->unk_9F  = 0;
        ((CMooGooActor *) effect)->unk_A0  = 0;
        ((CMooGooActor *) effect)->unk_A1  = 0;
        ((CMooGooActor *) effect)->unk_A2  = 0;
        ((CMooGooActor *) effect)->unk_A3  = 0;
        Mem_Set((u8 *) &((CMooGooActor *) effect)->pos.z, 0, 8);
        ((CMooGooActor *) effect)->flags &= ~1;
        ((CMooGooActor *) effect)->type = 0x12;
    }
    ((CMooGooActor *) effect)->velocity.y = (((CMooGooActor *) effect)->velocity.y & ~0xC00) | 0x400;
    CActorSprite_SetPaletteSlot(effect, 0xB);
    ((CMooGooActor *) effect)->flags = ((CMooGooActor *) effect)->flags | 0x200011;
    position.y                       = 0x58000;
    position.x                       = (data_ov010_0215279c[monkey * 8] + 8) << 12;
    b                                = position;
    ((CMooGooActor *) effect)->posX  = b.x;
    ((CMooGooActor *) effect)->posY  = b.y;
    CActorSprite_SetResource(effect, gMooGooRainbowImage, b.y);
    *(void **) (effect + 0x78)                 = (void *) CMooGooMonkey_UpdateShuffleEffect;
    *(u16 *) &((CMooGooActor *) effect)->rot.x = 0x28;
    ((CMooGooActor *) effect)->unk_9C          = (u8) monkey;
    return effect;
}
