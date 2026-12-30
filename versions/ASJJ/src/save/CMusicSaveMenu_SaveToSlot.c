/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern s32 gState;
extern CPopupManager *gGame;

void BitStream_WriteBits8(void *p, u32 a, s32 b);
void Mem_Copy(void *dst, void *src, s32 n);
void Game_OpenMenu(void *a, s32 b, s32 c, s32 d, void *e, s32 f);
void Game_ShowPopup(void *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void State_SetFlag(s32 a, s32 b, s32 c);

/* Saves under the typed name in slot slot (0 to 2): a song on the card with its name at State+0x46B4, or a 0x40
 * byte ringtone at State+0x46E4. */
void CMusicSaveMenu_SaveToSlot(CMusicSaveMenu *self, u8 slot) {
    u32 i;
    u8 *typedName;
    s32 savedPos;
    u8 *stream;
    u8 *callbackPtr;

    stream          = *(u8 **) (self->mixerSession + 0xf4);
    i               = 0;
    savedPos        = *(s32 *) stream;
    *(s32 *) stream = 0;
    typedName       = (u8 *) self + 0x88;
    while (i < 0xa && typedName[i] != 0) {
        BitStream_WriteBits8(*(void **) (self->mixerSession + 0xf4), typedName[i], 8);
        i += 1;
    }
    if ((s32) i < 0xf) {
        do {
            BitStream_WriteBits8(*(void **) (self->mixerSession + 0xf4), 0, 8);
            i += 1;
        } while ((s32) i < 0xf);
    }
    *(s32 *) (*(u8 **) (self->mixerSession + 0xf4)) = 0x78;
    BitStream_WriteBits8(*(void **) (self->mixerSession + 0xf4), 1, 8);
    *(s32 *) (*(u8 **) (self->mixerSession + 0xf4)) = savedPos;
    switch (self->saveKind) {
        case 0:
            State_SetFlag(gState, 0x51, 1);
            Mem_Copy((u8 *) gState + 0x46b4 + (slot << 4), *(void **) (*(u8 **) (self->mixerSession + 0xf4) + 8), 0x10);
            callbackPtr = ((u8 *) self);
            if (self != 0) {
                callbackPtr = (u8 *) &self->vblankVtable;
            }
            gGame->popupCallback = callbackPtr;
            Game_ShowPopup(gGame, 0x97B, 0x97A, 3, 0, 1);
            self->saveSlot = slot;
            break;
        case 1:
            Mem_Copy((u8 *) gState + 0x46e4 + (slot << 6), *(void **) (*(u8 **) (self->mixerSession + 0xf4) + 8), 0x40);
            Game_OpenMenu(gGame, 0x12, 1, 2, self->mixerSession, 0);
            break;
    }
}
