/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func020891ecItem {
    u8 unk_00[0x50];
    s32 unk_50;
    s32 unk_54;
} Func020891ecItem;

typedef struct Func020891ecObj {
    u8 unk_00[0x18];
    Func020891ecItem *unk_18[17];
    u16 unk_5C[0x13];
    s16 unk_82;
    s16 unk_84;
    u8 unk_86[0x36];
    u8 unk_BC[0x10];
    u8 unk_CC;
    u8 unk_CD;
    u8 unk_CE[2];
    u8 unk_D0;
} Func020891ecObj;

typedef struct Func020891ecArgs {
    u8 *str;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
} Func020891ecArgs;

void Text_SetFont(s32 a, s32 b, s32 c);
void *CActorSprite_CreateText(Func020891ecArgs *args);
void CActorSprite_SetPriority(void *a, s32 b);
s32 Text_MeasureWidth(u8 *s);

/* Appends character *charPtr to the typed text (+0x5C) if the maximum length +0xBD is not reached, and creates its
 * sprite after the previous ones. */
void Keyboard_TypeChar(void *keyboard, u8 *charPtr) {
    Func020891ecObj *self;
    u8 charStr[4];
    Func020891ecArgs args;
    s32 fxPos;

    self = (Func020891ecObj *) keyboard;
    if (self->unk_CC >= self->unk_CD) {
        return;
    }
    charStr[0]                     = charPtr[0];
    charStr[1]                     = charPtr[1];
    charStr[2]                     = 0;
    self->unk_5C[self->unk_CC]     = *(u16 *) charStr;
    self->unk_5C[self->unk_CC + 1] = 0;
    Text_SetFont(3, 0, 0);
    args.str                           = charStr;
    self->unk_18[self->unk_CC]         = CActorSprite_CreateText(&args);
    fxPos                              = self->unk_82 << 12;
    args.unk_04                        = fxPos;
    args.unk_0C                        = fxPos;
    self->unk_18[self->unk_CC]->unk_50 = fxPos;
    fxPos                              = self->unk_84 << 12;
    args.unk_08                        = fxPos;
    args.unk_10                        = fxPos;
    self->unk_18[self->unk_CC]->unk_54 = fxPos;
    CActorSprite_SetPriority(self->unk_18[self->unk_CC], self->unk_D0);
    self->unk_BC[self->unk_CC] = Text_MeasureWidth(charStr);
    self->unk_82               = self->unk_82 + self->unk_BC[self->unk_CC];
    self->unk_CC               = self->unk_CC + 1;
}
