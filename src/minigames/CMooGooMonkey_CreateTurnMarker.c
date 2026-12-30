/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern void *Mem_New(s32, s32, s32);
extern void CActorSprite_Ctor(void *, s32);
extern void Mem_Set(void *, s32, s32);
extern void CActorSprite_SetPaletteSlot(void *, s32);
extern void CActorSprite_SetResource(void *, s32);
extern void CActorSprite_SetAnimation(void *, s32, u16, s32);
extern u8 CMooGooActor_vtable;
extern s32 data_ov010_02152c4c[];
extern u16 data_ov010_02152b0c;
extern u8 CMooGooMonkey_UpdateTurnMarker;

typedef struct {
    s32 x;
    s32 y;
} Vec;

/* Creates the animated fruit placed in front of the score of current player player and gives it its update
 * function. */
u8 *CMooGooMonkey_CreateTurnMarker(s32 arg0, u8 player) {
    s32 xa[2];
    s32 xb[2];
    u8 *marker;
    s32 posX;
    s32 posY;
    s32 imageId;
    s32 z;

    marker = (u8 *) Mem_New(0xA4, 3, 4);
    if (marker != 0) {
        CActorSprite_Ctor(marker, 2);
        z                                  = 0;
        *(u8 **) marker                    = &CMooGooActor_vtable;
        *(s32 *) (marker + 0x74)           = z;
        ((CMooGooActor *) marker)->pos.x   = z;
        ((CMooGooActor *) marker)->pos.y   = z;
        ((CMooGooActor *) marker)->rot.y   = z;
        ((CMooGooActor *) marker)->rot.z   = z;
        ((CMooGooActor *) marker)->scale.x = arg0;
        ((CMooGooActor *) marker)->unk_9C  = z;
        ((CMooGooActor *) marker)->unk_9D  = z;
        ((CMooGooActor *) marker)->unk_9E  = z;
        ((CMooGooActor *) marker)->unk_9F  = z;
        ((CMooGooActor *) marker)->unk_A0  = z;
        ((CMooGooActor *) marker)->unk_A1  = z;
        ((CMooGooActor *) marker)->unk_A2  = z;
        ((CMooGooActor *) marker)->unk_A3  = z;
        Mem_Set((u8 *) &((CMooGooActor *) marker)->pos.z, 0, 8);
        ((CMooGooActor *) marker)->flags = ((CMooGooActor *) marker)->flags & ~1;
        ((CMooGooActor *) marker)->type  = 0x12;
    }
    marker[0x87]                          = player;
    ((CMooGooActor *) marker)->velocity.y = (((CMooGooActor *) marker)->velocity.y & ~0xC00) | 0x800;
    if (marker[0x87] == 0) {
        CActorSprite_SetPaletteSlot(marker, 8);
    } else {
        CActorSprite_SetPaletteSlot(marker, 7);
    }
    posY                            = (player * 0xD + 0x84) << 12;
    posX                            = 0xF000;
    ((Vec *) xa)->y                 = posY;
    ((Vec *) xb)->y                 = posY;
    ((Vec *) xa)->x                 = posX;
    ((Vec *) xb)->x                 = posX;
    ((CMooGooActor *) marker)->posX = posX;
    ((CMooGooActor *) marker)->posY = ((Vec *) xb)->y;
    imageId                         = data_ov010_02152c4c[player];
    CActorSprite_SetResource(marker, imageId);
    CActorSprite_SetAnimation(marker, imageId, data_ov010_02152b0c, 0);
    ((CMooGooActor *) marker)->flags = ((CMooGooActor *) marker)->flags | 0x200011;
    *(u8 **) (marker + 0x78)         = &CMooGooMonkey_UpdateTurnMarker;
    return marker;
}
