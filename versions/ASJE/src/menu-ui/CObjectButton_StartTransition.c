/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetResource(void *, M2C_UNK *);
void *RomBin_Get(u16);
M2C_UNK Sound_Play(s32);
extern M2C_UNK data_02127748;

/* Starts the switch animation between plan and list: hides the footprint and the 3D actor, plays sound 0x175. */
void CObjectButton_StartTransition(void *self) {
    volatile s32 tmp[6];
    s32 a;
    s32 b;
    u8 *bytes = (u8 *) self;
    s32 *roomActor;

    ((CObjectButton *) bytes)->isInTransition = 1;
    tmp[0]                                    = 0;
    tmp[1]                                    = 0;
    ((CObjectButton *) bytes)->grabOffsetX    = 0;
    a                                         = tmp[1];
    tmp[4]                                    = a;
    ((CObjectButton *) bytes)->grabOffsetY    = a;
    a                                         = ((CObjectButton *) bytes)->pos.z;
    tmp[2]                                    = a;
    b                                         = ((CObjectButton *) bytes)->rot.x;
    tmp[3]                                    = b;
    ((CObjectButton *) bytes)->screenX        = a;
    b                                         = tmp[3];
    tmp[5]                                    = b;
    ((CObjectButton *) bytes)->screenY        = b;
    ((CObjectButton *) bytes)->scale.y &= ~1;
    roomActor = (s32 *) ((CObjectButton *) bytes)->roomActor;
    roomActor[1] &= ~1;
    ((CObjectButton *) bytes)->flags |= 1;
    CActorSprite_SetResource(self, &data_02127748);
    ((CObjectButton *) bytes)->flags |= 0x10;
    ((CObjectButton *) bytes)->velocity.y &= ~0xC00;
    ((CObjectButton *) bytes)->transitionTimer =
        *(u16 *) ((u8 *) RomBin_Get(*(u16 *) (((CObjectButton *) bytes)->resource + 2)) + 6);
    Sound_Play(0x175);
}
