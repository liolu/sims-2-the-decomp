/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u16 a;
} S16;
typedef struct {
    u16 a, b, c;
} T6;

s32 Stylus_FindRect(s32, A16, void *, s32, s32 *);
void Text_SetLayer(S16);
void Text_SetFont(s32, s32, s32);
s32 Text_GetString(u16);
s32 Text_DrawLine(s32, s32, s32, s32, s32);
void CMusicGame_SaveSession(u8 *);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
void CMusicGame_SetState(u8 *, s32, s32);
s32 CMusicGame_StartPlayback(u8 *, s32);
void SoundMixer_Mix(s32);
extern u16 data_02125088;
extern u8 data_021250a0[];
extern u8 data_021349d0[];
extern s32 gGame;
extern s32 gStylus;

/* Handles the "keep the song?" question: Yes opens the save screen (menu 19), No erases the recording, Listen
 * replays it. */
void CMusicGame_UpdateSavePrompt(u8 *self) {
    s32 hitIndex;
    s32 flags;
    s32 v;
    s32 y;
    s32 i;
    s32 x;
    T6 tbl;
    T6 tbl2;
    T6 tbl3;
    s32 za;
    s32 zb;
    s32 c60;
    s32 za2;
    s32 zb2;
    s32 c602;
    s32 za3;
    s32 zb3;
    s32 r;
    s32 t;
    s32 t0;
    u8 *p;
    u8 *q;

    A16 key = *(A16 *) (self + 0x8da);
    if (Stylus_FindRect(gStylus, key, data_021250a0, 3, &hitIndex) == 0) {
        hitIndex = 3;
    }
    flags = ((CMusicGame *) self)->stylusFlags;
    if (flags & 2) {
        v = hitIndex;
        if (v == 3) {
            return;
        }
        tbl = *(T6 *) data_021349d0;
        y   = 0x40;
        Text_SetLayer(*(S16 *) &data_02125088);
        i   = 0;
        x   = 0x46;
        za  = 0;
        zb  = 0;
        c60 = 0x60;
        do {
            Text_SetFont(3, i == v ? 3 : za, zb);
            r = Text_GetString(((u16 *) &tbl)[i]);
            y = Text_DrawLine(y, x, c60, r, 1);
            x += 0x3a;
            i++;
        } while (i < 3);
        ((CMusicGame *) self)->pressedItem = hitIndex;
        ((CMusicGame *) self)->hoveredItem = hitIndex;
        return;
    }
    if (flags & 1) {
        if (hitIndex != ((CMusicGame *) self)->hoveredItem) {
            v = ((CMusicGame *) self)->pressedItem;
            if (hitIndex != v) {
                v = 3;
            }
            tbl2 = *(T6 *) data_021349d0;
            y    = 0x40;
            Text_SetLayer(*(S16 *) &data_02125088);
            i    = 0;
            x    = 0x46;
            za2  = 0;
            zb2  = 0;
            c602 = 0x60;
            do {
                Text_SetFont(3, i == v ? 3 : za2, zb2);
                r = Text_GetString(((u16 *) &tbl2)[i]);
                y = Text_DrawLine(y, x, c602, r, 1);
                x += 0x3a;
                i++;
            } while (i < 3);
        }
        ((CMusicGame *) self)->hoveredItem = hitIndex;
        return;
    }
    if ((flags & 4) == 0) {
        return;
    }
    v = ((CMusicGame *) self)->pressedItem;
    if (v != 3 && ((CMusicGame *) self)->hoveredItem == v) {
        y = 0x40;
        if ((((CMusicGame *) self)->mixerFlags & 0x20) == 0) {
            ((CMusicGame *) self)->mixerFlags |= 1;
        }
        tbl3 = *(T6 *) data_021349d0;
        Text_SetLayer(*(S16 *) &data_02125088);
        i   = 0;
        x   = 0x46;
        za3 = 0;
        zb3 = 0;
        do {
            Text_SetFont(3, i == 3 ? 3 : za3, zb3);
            r = Text_GetString(((u16 *) &tbl3)[i]);
            y = Text_DrawLine(y, x, 0x60, r, 1);
            x += 0x3a;
            i++;
        } while (i < 3);
        switch (((CMusicGame *) self)->pressedItem) {
            case 0:
                ((CMusicGame *) self)->mixerRecordLength    = 0;
                ((CMusicGame *) self)->keyboardRecordLength = 0;
                CMusicGame_SaveSession(self);
                Game_OpenMenu(gGame, 0x13, 1, ((CMusicGame *) self)->gameMode, (s32) ((CMusicGame *) self)->sessionBackup, 0);
                break;
            case 1:
                ((CMusicGame *) self)->mixerRecordLength        = 0;
                ((CMusicGame *) self)->keyboardRecordLength     = 0;
                *(u8 **) (((CMusicGame *) self)->player + 0x14) = *(u8 **) (((CMusicGame *) self)->patterns + 0x10);
                ((CMusicGame *) self)->keyboardState            = **(u8 **) (((CMusicGame *) self)->player + 0x14) + 1;
                p                                               = ((CMusicGame *) self)->player;
                *(u8 **) (p + 0x14)                             = *(u8 **) (p + 0x14) + 1;
                ((CMusicGame *) self)->octaveShift              = 0;
                ((CMusicGame *) self)->unk_8E9                  = 0;
                i                                               = 0;
                do {
                    p        = self + i;
                    p[0xa60] = 0xd;
                    i++;
                    p[0x8e3] = 0xd;
                } while (i < 3);
                ((CMusicGame *) self)->mixerFlags   = ((CMusicGame *) self)->mixerFlags & ~0x50;
                ((CMusicGame *) self)->requestFlags = ((CMusicGame *) self)->requestFlags | 4;
                CMusicGame_SetState(self, 0, 0);
                break;
            case 2:
                if (((CMusicGame *) self)->mixerFlags & 0x10) {
                    *(u8 **) (((CMusicGame *) self)->player + 0x14) = *(u8 **) (((CMusicGame *) self)->patterns + 0x10);
                    ((CMusicGame *) self)->keyboardState            = **(u8 **) (((CMusicGame *) self)->player + 0x14) + 1;
                    p                                               = ((CMusicGame *) self)->player;
                    *(u8 **) (p + 0x14)                             = *(u8 **) (p + 0x14) + 1;
                    ((CMusicGame *) self)->octaveShift              = 0;
                    ((CMusicGame *) self)->unk_8E9                  = 0;
                    i                                               = 0;
                    do {
                        q        = self + i;
                        q[0xa60] = 0xd;
                        i++;
                        q[0x8e3] = 0xd;
                    } while (i < 3);
                    ((CMusicGame *) self)->mixerFlags   = ((CMusicGame *) self)->mixerFlags & ~0x50;
                    ((CMusicGame *) self)->requestFlags = ((CMusicGame *) self)->requestFlags | 4;
                    return;
                }
                CMusicGame_StartPlayback(self, 1);
                return;
        }
        t = ((CMusicGame *) self)->mixerFlags;
        if ((t & 0x20) == 0) {
            if (((CMusicGame *) self)->requestFlags & 1) {
                ((volatile u8 *) self)[0xa52] = t & ~8;
                ((volatile u8 *) self)[0xa52] = ((volatile u8 *) self)[0xa52] | 0x20;
                x                             = ((volatile u8 *) self)[0xa52] & 8;
                if (x == 0) {
                    do {
                        SoundMixer_Mix(x);
                        x = ((volatile u8 *) self)[0xa52] & 8;
                    } while (x == 0);
                }
                ((volatile u8 *) self)[0xa52]       = ((volatile u8 *) self)[0xa52] & ~0x20;
                ((CMusicGame *) self)->requestFlags = ((CMusicGame *) self)->requestFlags & ~1;
            }
            ((volatile u8 *) self)[0xa52] = ((volatile u8 *) self)[0xa52] & ~1;
        }
    }
    ((CMusicGame *) self)->pressedItem = 3;
    ((CMusicGame *) self)->hoveredItem = 3;
}
