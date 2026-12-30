/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;

extern u16 data_ov009_0214c054;
extern u8 data_027e20d0;

void CActorSprite_PlayAnimScript(void *a, s32 b, s32 c);
void Bg_SetControl(s32 a, U16One b);
void *Text_GetString(s32 a);
void *CActorSprite_CreateText(void *a);
void CActorSprite_CenterTextAt(void *a, s32 b, s32 c);
void CActorSprite_SetFrame(void *, s32);

/* Shows the result of the dig: type = object type (names at texts 0x48C + 2 x type), added = 0 for the message
 * saying the pockets are full (0x489/0x48A). */
void MetalDetector_ShowFindResult(MetalDetector *display, s32 type, s32 added) {
    void *textPtr[2];
    s32 *sprite;

    CActorSprite_PlayAnimScript(display->retrieveButton, 0x1abb, 0);
    sprite = (s32 *) display->retrieveButton;
    sprite[1] |= 0x10;
    Bg_SetControl(1, *(U16One *) &data_ov009_0214c054);
    if (added != 0) {
        textPtr[0]           = Text_GetString(0x488);
        display->textSprites = CActorSprite_CreateText(textPtr);
        CActorSprite_CenterTextAt(display->textSprites, 0x80, 0x30);
        textPtr[0]      = Text_GetString(0x48c + type * 2);
        display->unk_50 = CActorSprite_CreateText(textPtr);
        CActorSprite_CenterTextAt(display->unk_50, 0x80, 0x44);
        textPtr[0] = Text_GetString(0x48d + type * 2);
        if (*(u8 *) textPtr[0] != 0 && ((u8 *) textPtr[0])[1] != 0) {
            display->unk_54 = CActorSprite_CreateText(textPtr);
            CActorSprite_CenterTextAt(display->unk_54, 0x80, 0x58);
        } else {
            display->unk_54 = 0;
        }
        display->unk_58 = 0;
    } else {
        display->textSprites = 0;
        textPtr[1]           = Text_GetString(0x489);
        display->unk_50      = CActorSprite_CreateText(&textPtr[1]);
        CActorSprite_CenterTextAt(display->unk_50, 0x80, 0x30);
        textPtr[1]      = Text_GetString(0x48a);
        display->unk_54 = CActorSprite_CreateText(&textPtr[1]);
        CActorSprite_CenterTextAt(display->unk_54, 0x80, 0x44);
        display->unk_58 = 0;
    }
    display->showingFind = 1;
    sprite               = (s32 *) display->targetSprite;
    if (sprite != 0) {
        sprite[1] &= ~1;
    }
    *(s32 *) &data_027e20d0 = 0;
    if (display->showingFind == 1) {
        return;
    }
    *(u16 *) ((u8 *) display->retrieveButton + 0x24) = 0xffff;
    sprite                                           = (s32 *) display->retrieveButton;
    sprite[1] &= ~0x10;
    CActorSprite_SetFrame(display->retrieveButton, 0);
}
