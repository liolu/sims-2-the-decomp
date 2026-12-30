/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func0208930cItem {
    u8 unk_00[0x50];
    s32 unk_50;
    s32 unk_54;
} Func0208930cItem;

typedef struct Func0208930cObj {
    u8 unk_00[0x18];
    Func0208930cItem *unk_18[17];
    u8 unk_5C[0x16];
    s16 unk_72;
    s16 unk_74;
    u8 unk_76[0x36];
    u8 unk_AC[0x10];
    u8 unk_BC;
    u8 unk_BD;
    u8 unk_BE[2];
    u8 unk_C0;
} Func0208930cObj;

typedef struct Func0208930cArgs {
    u8 *str;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
} Func0208930cArgs;

void Text_SetFont(s32 a, s32 b, s32 c);
void *CActorSprite_CreateText(Func0208930cArgs *args);
void CActorSprite_SetPriority(void *a, s32 b);
s32 Text_MeasureWidth(u8 *s);

/* Appends character *charPtr to the typed text (+0x5C) if the maximum length +0xBD is not reached, and creates its
 * sprite after the previous ones. */
void Keyboard_TypeChar(void *keyboard, u8 *charPtr) {
    Func0208930cObj *self;
    u8 charStr[2];
    Func0208930cArgs args;
    s32 fxPos;

    self = (Func0208930cObj *) keyboard;
    if (self->unk_BC >= self->unk_BD) {
        return;
    }
    charStr[0]                     = charPtr[0];
    charStr[1]                     = 0;
    self->unk_5C[self->unk_BC]     = charStr[0];
    self->unk_5C[self->unk_BC + 1] = 0;
    Text_SetFont(3, 0, 0);
    args.str                           = charStr;
    self->unk_18[self->unk_BC]         = CActorSprite_CreateText(&args);
    fxPos                              = self->unk_72 << 12;
    args.unk_04                        = fxPos;
    args.unk_0C                        = fxPos;
    self->unk_18[self->unk_BC]->unk_50 = fxPos;
    fxPos                              = self->unk_74 << 12;
    args.unk_08                        = fxPos;
    args.unk_10                        = fxPos;
    self->unk_18[self->unk_BC]->unk_54 = fxPos;
    CActorSprite_SetPriority(self->unk_18[self->unk_BC], self->unk_C0);
    self->unk_AC[self->unk_BC] = Text_MeasureWidth(charStr);
    self->unk_72               = self->unk_72 + self->unk_AC[self->unk_BC];
    self->unk_BC               = self->unk_BC + 1;
}
