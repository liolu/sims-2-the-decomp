/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 a;
    u16 b;
} U16Pair;

typedef struct {
    u16 a;
} U16One;

void Keyboard_Open(u8 *, u8 *, s32, U16Pair, U16Pair, U16One, s32, s32, s32);
void Keyboard_SetText(u8 *, s32);
s32 CCreateASim_Name_UpdateSkinTone(u8 *, s32);
s32 CCreateASim_Name_UpdateGender(u8 *);
s32 Keyboard_Update(u8 *);
void CActorSprite_SetFrame(s32, s32);
extern u8 data_ov003_0214fb78[];
extern u16 data_ov003_02150b20;
extern GameState *gState;

/* First page: prepares the touch keyboard (7 characters) with the saved name, then handles skin tone, gender and
 * keyboard switching (0xC37 to 0xC39). */
void CCreateASim_Name_Update(CCreateASim_Name *self) {
    U16Pair pb;
    U16Pair pa;
    s32 handled;
    s32 key;

    if (self->keyboardOpened == 0) {
        self->keyboardOpened = 1;
        pa.a                 = 0x4F;
        pa.b                 = 0x46;
        pb.a                 = 0x7A;
        pb.b                 = 0x33;
        Keyboard_Open((u8 *) self + 0x14, data_ov003_0214fb78, 7, pb, pa, *(U16One *) &data_ov003_02150b20, 1, 0xF, 0);
        Keyboard_SetText(((u8 *) self) + 0x14, ((s32) gState) + 0x53);
    }
    handled = CCreateASim_Name_UpdateSkinTone(((u8 *) self), 0);
    if (handled == 0) {
        handled = CCreateASim_Name_UpdateGender(((u8 *) self));
    }
    if (handled != 0) {
        return;
    }
    key = Keyboard_Update((u8 *) self + 0x14);
    if (key != 0xC37 && key != 0xC38 && key != 0xC39) {
        return;
    }
    CActorSprite_SetFrame(*(s32 *) ((s32) self->sprites + ((self->keyboardLayout + 1) * 4)), 0);
    self->keyboardLayout = (u16) (key + 0xFFFFF3C9);
    CActorSprite_SetFrame(*(s32 *) ((s32) self->sprites + ((self->keyboardLayout + 1) * 4)), 1);
}
