/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Text_SetFont(s32 a, s32 b, s32 c);
void *CActorSprite_CreateText(volatile s32 *a);
void CActorSprite_SetPriority(void *a, s32 b);
u8 Text_MeasureWidth(volatile s32 *a);

/* Appends character *charPtr to the typed text (+0x5C) if the maximum length +0xBD is not reached, and creates its
 * sprite after the previous ones. */
void Keyboard_TypeChar(void *keyboard, u8 *charPtr) {
    u8 *self;
    volatile s32 sp[6];
    volatile u8 *sb;
    s32 r1;
    s32 r0;
    void *obj;

    self = (u8 *) keyboard;
    if (self[0xBC] >= self[0xBD]) {
        return;
    }
    *(volatile u8 *) &sp[0]         = charPtr[0];
    *((volatile u8 *) &sp[0] + 1)   = 0;
    (self + self[0xBC])[0x5C]       = *(volatile u8 *) &sp[0];
    (self + (self[0xBC] + 1))[0x5C] = 0;
    Text_SetFont(3, 0, 0);
    sp[1]                                                              = (s32) sp;
    obj                                                                = CActorSprite_CreateText(&sp[1]);
    *(void **) (self + self[0xBC] * 4 + 0x18)                          = obj;
    r1                                                                 = (*(s16 *) (self + 0x72)) << 12;
    sp[2]                                                              = r1;
    sp[4]                                                              = r1;
    *(s32 *) ((u8 *) *(void **) (self + self[0xBC] * 4 + 0x18) + 0x50) = r1;
    r1                                                                 = (*(s16 *) (self + 0x74)) << 12;
    sp[3]                                                              = r1;
    sp[5]                                                              = r1;
    *(s32 *) ((u8 *) *(void **) (self + self[0xBC] * 4 + 0x18) + 0x54) = r1;
    CActorSprite_SetPriority(*(void **) (self + self[0xBC] * 4 + 0x18), self[0xC0]);
    (self + self[0xBC])[0xAC] = Text_MeasureWidth(sp);
    *(s16 *) (self + 0x72)    = (s16) ((*(s16 *) (self + 0x72)) + (self + self[0xBC])[0xAC]);
    self[0xBC]                = self[0xBC] + 1;
}
