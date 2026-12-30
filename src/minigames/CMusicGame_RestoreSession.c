/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 a, b, c;
} W3;
typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[16];
} T32;

void SpriteGroup_SetField8(void *, u8);
void Mem_Delete(void *);

/* Copies the 0x108-byte session pointed to by +0x8C0 (instruments, settings, recordings, song) back into the menu,
 * then frees that block. */
void CMusicGame_RestoreSession(void *self) {
    u8 *game = (u8 *) self;
    u8 *s;
    u8 *section;
    s32 i;

    s                                    = ((CMusicGame *) game)->sessionBackup;
    ((CMusicGame *) game)->unk_9AC       = *(s32 *) s;
    ((CMusicGame *) game)->unk_9B0       = s[4];
    ((CMusicGame *) game)->unk_9B1       = s[5];
    ((CMusicGame *) game)->unk_9B2       = s[6];
    ((CMusicGame *) game)->unk_9B3       = s[7];
    ((CMusicGame *) game)->unk_9B4       = *(s32 *) (s + 8);
    ((CMusicGame *) game)->unk_9B8       = *(s32 *) (s + 0xC);
    ((CMusicGame *) game)->unk_9BC       = *(s32 *) (s + 0x10);
    ((CMusicGame *) game)->unk_9C0       = *(s32 *) (s + 0x14);
    ((CMusicGame *) game)->unk_9C4       = *(s32 *) (s + 0x18);
    ((CMusicGame *) game)->unk_9C8       = *(s32 *) (s + 0x1C);
    ((CMusicGame *) game)->unk_9CC       = s[0x20];
    ((CMusicGame *) game)->unk_9CD       = s[0x21];
    ((CMusicGame *) game)->unk_9CE       = s[0x22];
    ((CMusicGame *) game)->unk_9CF       = s[0x23];
    s                                    = ((CMusicGame *) game)->sessionBackup;
    ((CMusicGame *) game)->unk_9D0       = s[0x24];
    section                              = s + 0x24;
    ((CMusicGame *) game)->unk_9D1       = section[1];
    ((CMusicGame *) game)->unk_9D2       = section[2];
    ((CMusicGame *) game)->unk_9D3       = section[3];
    ((CMusicGame *) game)->unk_9D4       = *(u16 *) (section + 4);
    ((CMusicGame *) game)->unk_9D6       = *(s8 *) (section + 6);
    ((CMusicGame *) game)->unk_9D7       = section[7];
    ((CMusicGame *) game)->unk_9D8       = section[8];
    ((CMusicGame *) game)->unk_9D9       = section[9];
    ((CMusicGame *) game)->unk_9DA       = section[0xA];
    ((CMusicGame *) game)->unk_9DB       = section[0xB];
    ((CMusicGame *) game)->sampleBufferA = *(s32 *) (section + 0xC);
    ((CMusicGame *) game)->sampleBufferB = *(s32 *) (section + 0x10);
    *(W3 *) (game + 0x9E4)               = *(W3 *) (section + 0x14);
    s                                    = ((CMusicGame *) game)->sessionBackup;
    ((CMusicGame *) game)->unk_9F0       = *(s32 *) (s + 0x44);
    section                              = s + 0x44;
    ((CMusicGame *) game)->unk_9F4       = section[4];
    ((CMusicGame *) game)->unk_9F5       = section[5];
    ((CMusicGame *) game)->unk_9F6       = section[6];
    ((CMusicGame *) game)->unk_9F7       = section[7];
    ((CMusicGame *) game)->unk_9F8       = *(s32 *) (section + 8);
    ((CMusicGame *) game)->unk_9FC       = *(s32 *) (section + 0xC);
    ((CMusicGame *) game)->unk_A00       = *(s32 *) (section + 0x10);
    ((CMusicGame *) game)->unk_A04       = *(s32 *) (section + 0x14);
    ((CMusicGame *) game)->unk_A08       = *(s32 *) (section + 0x18);
    ((CMusicGame *) game)->unk_A0C       = *(s32 *) (section + 0x1C);
    ((CMusicGame *) game)->unk_A10       = section[0x20];
    ((CMusicGame *) game)->unk_A11       = section[0x21];
    ((CMusicGame *) game)->unk_A12       = section[0x22];
    ((CMusicGame *) game)->unk_A13       = section[0x23];
    s                                    = ((CMusicGame *) game)->sessionBackup;
    ((CMusicGame *) game)->unk_A14       = s[0x68];
    section                              = s + 0x68;
    ((CMusicGame *) game)->unk_A15       = section[1];
    ((CMusicGame *) game)->unk_A16       = section[2];
    ((CMusicGame *) game)->unk_A17       = section[3];
    ((CMusicGame *) game)->unk_A18       = *(u16 *) (section + 4);
    ((CMusicGame *) game)->unk_A1A       = *(s8 *) (section + 6);
    ((CMusicGame *) game)->unk_A1B       = section[7];
    ((CMusicGame *) game)->unk_A1C       = section[8];
    ((CMusicGame *) game)->unk_A1D       = section[9];
    ((CMusicGame *) game)->unk_A1E       = section[0xA];
    ((CMusicGame *) game)->unk_A1F       = section[0xB];
    ((CMusicGame *) game)->unk_A20       = *(s32 *) (section + 0xC);
    ((CMusicGame *) game)->unk_A24       = *(s32 *) (section + 0x10);
    *(W3 *) (game + 0xA28)               = *(W3 *) (section + 0x14);
    for (i = 0; i < 2; i++) {
        ((s32 *) &((CMusicGame *) game)->micBufferA)[i] = ((s32 *) (((CMusicGame *) game)->sessionBackup + 0x88))[i];
    }
    ((CMusicGame *) game)->micData              = *(s32 *) (((CMusicGame *) game)->sessionBackup + 0x90);
    s                                           = ((CMusicGame *) game)->sessionBackup;
    ((CMusicGame *) game)->keyboardState        = *(u16 *) (s + 0x94);
    section                                     = s + 0x94;
    ((CMusicGame *) game)->trackMask            = section[2];
    *(P2 *) (game + 0x8E3)                      = *(P2 *) (section + 3);
    ((CMusicGame *) game)->unk_8E5              = section[5];
    ((CMusicGame *) game)->octaveShift          = *(s8 *) (section + 6);
    ((CMusicGame *) game)->instrumentType       = section[7];
    ((CMusicGame *) game)->currentVoice         = section[8];
    ((CMusicGame *) game)->unk_8E9              = section[9];
    ((CMusicGame *) game)->filterSlider1        = section[0xA];
    ((CMusicGame *) game)->filterSlider2        = section[0xB];
    ((CMusicGame *) game)->tempo                = section[0xC];
    ((CMusicGame *) game)->patternIndex         = section[0xD];
    *(T32 *) (game + 0x8EE)                     = *(T32 *) (section + 0xE);
    s                                           = ((CMusicGame *) game)->sessionBackup;
    ((CMusicGame *) game)->unk_90E              = *(u16 *) (s + 0xC2);
    section                                     = s + 0xC2;
    ((CMusicGame *) game)->savedTrackMask       = section[2];
    *(P2 *) (game + 0x911)                      = *(P2 *) (section + 3);
    ((CMusicGame *) game)->unk_913              = section[5];
    ((CMusicGame *) game)->unk_914              = *(s8 *) (section + 6);
    ((CMusicGame *) game)->unk_915              = section[7];
    ((CMusicGame *) game)->unk_916              = section[8];
    ((CMusicGame *) game)->unk_917              = section[9];
    ((CMusicGame *) game)->unk_918              = section[0xA];
    ((CMusicGame *) game)->unk_919              = section[0xB];
    ((CMusicGame *) game)->unk_91A              = section[0xC];
    ((CMusicGame *) game)->unk_91B              = section[0xD];
    *(T32 *) (game + 0x91C)                     = *(T32 *) (section + 0xE);
    s                                           = ((CMusicGame *) game)->sessionBackup;
    section                                     = s + 0xF0;
    ((CMusicGame *) game)->songDataId           = *(u16 *) section;
    ((CMusicGame *) game)->songNameText         = ((u16 *) section)[1];
    ((CMusicGame *) game)->bitStream            = *(s32 *) (((CMusicGame *) game)->sessionBackup + 0xF4);
    ((CMusicGame *) game)->mixerRecordStart     = *(s32 *) (((CMusicGame *) game)->sessionBackup + 0xF8);
    ((CMusicGame *) game)->mixerRecordLength    = *(u16 *) (((CMusicGame *) game)->sessionBackup + 0x100);
    ((CMusicGame *) game)->keyboardRecordStart  = *(s32 *) (((CMusicGame *) game)->sessionBackup + 0xFC);
    ((CMusicGame *) game)->keyboardRecordLength = *(u16 *) (((CMusicGame *) game)->sessionBackup + 0x102);
    ((CMusicGame *) game)->songIndex            = *(u8 *) (((CMusicGame *) game)->sessionBackup + 0x104);
    SpriteGroup_SetField8(game, *(u8 *) (((CMusicGame *) game)->sessionBackup + 0x105));
    Mem_Delete(((CMusicGame *) game)->sessionBackup);
    ((CMusicGame *) game)->sessionBackup = NULL;
}
