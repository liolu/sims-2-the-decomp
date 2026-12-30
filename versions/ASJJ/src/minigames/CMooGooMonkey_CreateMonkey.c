/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void *Mem_New(s32, s32, s32);
void CActorSprite_Ctor(void *, u16);
void Mem_Set(void *, s32, s32);
void CActorSprite_SetPaletteSlot(void *, s32);
void CActorSprite_SetResource(void *, s32);
void CMooGooMonkey_OnMonkeyTouched(void);

typedef struct {
    s32 x;
    s32 y;
} Vec;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} R16;
typedef struct {
    u8 x;
    u8 pad[7];
} TX;
typedef struct {
    s32 id;
    s32 pad;
} TI;
extern TX data_ov010_0215279c[];
extern TI data_ov010_02152798[];
extern R16 data_ov010_02152900;
extern u8 CMooGooActor_vtable[];

/* Creates the icon of monkey monkey (0 to 5, palette monkey + 1) at the top of the board, with its touch zone and
 * touch handler. */
void *CMooGooMonkey_CreateMonkey(void *self, s32 monkey) {
    s32 a1[2];
    R16 touchRect;
    s32 a2[2];
    u8 *icon;
    s32 posX;
    s32 y;

    icon = (u8 *) Mem_New(0xA4, 3, 4);
    if (icon != NULL) {
        CActorSprite_Ctor(icon, (u16) (monkey + 7));
        *(void **) icon                 = (void *) CMooGooActor_vtable;
        ((CMooGooActor *) icon)->unk_74 = 0;
        ((CMooGooActor *) icon)->pos.x  = 0;
        ((CMooGooActor *) icon)->pos.y  = 0;
        ((CMooGooActor *) icon)->rot.y  = 0;
        ((CMooGooActor *) icon)->rot.z  = 0;
        *(void **) (icon + 0x90)        = self;
        ((CMooGooActor *) icon)->unk_9C = 0;
        ((CMooGooActor *) icon)->unk_9D = 0;
        ((CMooGooActor *) icon)->unk_9E = 0;
        ((CMooGooActor *) icon)->unk_9F = 0;
        ((CMooGooActor *) icon)->unk_A0 = 0;
        ((CMooGooActor *) icon)->unk_A1 = 0;
        ((CMooGooActor *) icon)->unk_A2 = 0;
        ((CMooGooActor *) icon)->unk_A3 = 0;
        Mem_Set((u8 *) &((CMooGooActor *) icon)->pos.z, 0, 8);
        ((CMooGooActor *) icon)->flags = ((CMooGooActor *) icon)->flags & ~1;
        ((CMooGooActor *) icon)->type  = 0x12;
    }
    ((CMooGooActor *) icon)->velocity.y = (((CMooGooActor *) icon)->velocity.y & ~0xC00) | 0xC00;
    CActorSprite_SetPaletteSlot(icon, monkey + 1);
    ((CMooGooActor *) icon)->flags = ((CMooGooActor *) icon)->flags | 0x200009;
    y                              = 0x20000;
    ((Vec *) &a1[0])->y            = y;
    ((Vec *) &a2[0])->y            = y;
    posX                           = (data_ov010_0215279c[monkey].x + 8) << 12;
    ((Vec *) &a1[0])->x            = posX;
    ((Vec *) &a2[0])->x            = posX;
    ((CMooGooActor *) icon)->posX  = posX;
    ((CMooGooActor *) icon)->posY  = ((Vec *) &a2[0])->y;
    CActorSprite_SetResource(icon, data_ov010_02152798[monkey].id);
    *(void **) (icon + 0x7C)                   = (void *) CMooGooMonkey_OnMonkeyTouched;
    touchRect                                  = data_ov010_02152900;
    touchRect.x                                = ((CMooGooActor *) icon)->posX >> 12;
    touchRect.y                                = ((CMooGooActor *) icon)->posY >> 12;
    *(R16 *) &((CMooGooActor *) icon)->scale.y = touchRect;
    return icon;
}
