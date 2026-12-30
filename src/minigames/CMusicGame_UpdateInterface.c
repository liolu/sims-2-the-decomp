/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u16 a;
} S16;
typedef struct {
    s32 x, y, z;
} V3;

void CMusicGame_EncodeAndDrawMemory(u8 *);
s32 Stylus_FindRect(s32, A16, void *, s32, u32 *);
void Bg_DrawTileFrame(s32, s32, s32, s32, s32, s32, s32);
void Text_SetLayer(S16);
void Text_SetFont(s32, s32, s32);
s32 Text_GetString(u16);
s32 Text_DrawLine(s32, s32, s32, s32, s32);
void CMusicGame_UnloadSong(void *);
void CMusicGame_LoadSong(void *);
void Sound_Play(s32);
void CMusicGame_SetState(u8 *, s32, s32);
void SoundMixer_Mix(void);
void CMusicGame_UpdateSavePrompt(u8 *);
s32 MIC_StopAutoSampling(void);
void Music_SetSlotTempo(s32, s32);
void SoundFilter_MakeNone(V3 *);
void Sound_SetOutputFilter(V3);
void SoundFilter_MakeParams(V3 *, s32, s32, s32, s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
void Actor_SendMessage(s32, s32, s32, s32);
void CMusicGame_UpdateSprites(u8 *);
void CMusicGame_UpdatePulseColors(u8 *);

extern u16 data_0212555c;
typedef struct {
    u16 a, b;
} P16;
extern P16 data_0212558c[];
extern u8 data_021255b0[];
extern u8 data_0212560c[];
extern u8 data_0212564c[];
extern u8 data_02125664[];
extern CPopupManager *gGame;
extern s32 gStylus;
extern GameWorld *gWorld;
extern s32 gScreen;

static inline void Lock(u8 *o) {
    if ((o[0xa52] & 0x20) == 0) {
        o[0xa52] |= 1;
    }
}

static inline void Unlock(u8 *o) {
    if ((o[0xa52] & 0x20) == 0) {
        if (o[0xa6c] & 1) {
            o[0xa52] &= ~8;
            o[0xa52] = o[0xa52] | 0x20;
            if ((*(volatile u8 *) (o + 0xa52) & 8) == 0) {
                do {
                    SoundMixer_Mix();
                } while ((*(volatile u8 *) (o + 0xa52) & 8) == 0);
            }
            o[0xa52] = o[0xa52] & ~0x20;
            o[0xa6c] = o[0xa6c] & ~1;
        }
        o[0xa52] = o[0xa52] & ~1;
    }
}

/* Handles the stylus according to state +0xA55: song choice, help, final question, microphone and the play,
 * record, quit, genre and reset buttons. */
void CMusicGame_UpdateInterface(u8 *self) {
    u32 hitIndex;
    u32 cancelHit;
    V3 v34;
    V3 v40;
    s32 flags;
    s32 v;
    s32 i;
    s32 i2;
    s32 i3;
    s32 za;
    s32 zb;
    s32 c12;
    s32 za2;
    s32 zb2;
    s32 c122;
    s32 za3;
    s32 zb3;
    u32 t;
    s32 a;
    s32 b;
    s32 r;
    s32 state;
    s32 f4;
    s32 n;
    u8 *q;
    P16 *songEntry;

    CMusicGame_EncodeAndDrawMemory(self);
    if (((CMusicGame *) self)->recordState == 7) {
        if (Stylus_FindRect(gStylus, *(A16 *) (self + 0x8da), data_0212560c, ((CMusicGame *) self)->songCount, &hitIndex) ==
            0) {
            hitIndex = 8;
        }
        flags = ((CMusicGame *) self)->stylusFlags;
        if (flags & 2) {
            if (hitIndex != 8) {
                ((CMusicGame *) self)->pressedItem = hitIndex;
                ((CMusicGame *) self)->hoveredItem = hitIndex;
                v                                  = hitIndex;
                Bg_DrawTileFrame(1, 1, 1, 1, 2, 0xd, 0x14);
                Text_SetLayer(*(S16 *) &data_0212555c);
                Text_SetFont(0, 0, 0);
                Text_DrawLine(1, 0xe, 0x16, Text_GetString(0x6e3), 0);
                za  = 0;
                zb  = 0;
                c12 = 0x12;
                for (i = 0; i < ((CMusicGame *) self)->songCount; i++) {
                    Text_SetFont(3, i == v ? 3 : za, zb);
                    r = Text_GetString(data_0212558c[self[0xa63 + i]].b);
                    Text_DrawLine(0x19 + i * 0x18, c12, 0x24 + i * 0x10, r, 0);
                }
            }
        } else if (flags & 1) {
            if (hitIndex != ((CMusicGame *) self)->hoveredItem) {
                v = ((CMusicGame *) self)->pressedItem;
                if (hitIndex != v) {
                    v = 8;
                }
                Bg_DrawTileFrame(1, 1, 1, 1, 2, 0xd, 0x14);
                Text_SetLayer(*(S16 *) &data_0212555c);
                Text_SetFont(0, 0, 0);
                Text_DrawLine(1, 0xe, 0x16, Text_GetString(0x6e3), 0);
                za2  = 0;
                zb2  = 0;
                c122 = 0x12;
                for (i2 = 0; i2 < ((CMusicGame *) self)->songCount; i2++) {
                    Text_SetFont(3, i2 == v ? 3 : za2, zb2);
                    r = Text_GetString(data_0212558c[self[0xa63 + i2]].b);
                    Text_DrawLine(0x19 + i2 * 0x18, c122, 0x24 + i2 * 0x10, r, 0);
                }
            }
            ((CMusicGame *) self)->hoveredItem = hitIndex;
        } else if (flags & 4) {
            Lock(self);
            Bg_DrawTileFrame(1, 1, 1, 1, 2, 0xd, 0x14);
            Text_SetLayer(*(S16 *) &data_0212555c);
            Text_SetFont(0, 0, 0);
            Text_DrawLine(1, 0xe, 0x16, Text_GetString(0x6e3), 0);
            za3 = 0;
            zb3 = 0;
            for (i3 = 0; i3 < ((CMusicGame *) self)->songCount; i3++) {
                Text_SetFont(3, i3 == 8 ? 3 : za3, zb3);
                r = Text_GetString(data_0212558c[self[0xa63 + i3]].b);
                Text_DrawLine(0x19 + i3 * 0x18, 0x12, 0x24 + i3 * 0x10, r, 0);
            }
            if (hitIndex != 8 && hitIndex == ((CMusicGame *) self)->pressedItem) {
                CMusicGame_UnloadSong(self);
                ((CMusicGame *) self)->songIndex    = self[0xa63 + hitIndex];
                t                                   = ((CMusicGame *) self)->songIndex;
                songEntry                           = &data_0212558c[t];
                ((CMusicGame *) self)->songDataId   = songEntry->a;
                ((CMusicGame *) self)->songNameText = songEntry->b;
                CMusicGame_LoadSong(self);
                Sound_Play(0x159);
                CMusicGame_SetState(self, 0, 0);
            } else if (Stylus_FindRect(gStylus, *(A16 *) (self + 0x8da), data_02125664, 1, &cancelHit) != 0) {
                Sound_Play(0x160);
                CMusicGame_SetState(self, 0, 0);
            }
            ((CMusicGame *) self)->pressedItem = 8;
            ((CMusicGame *) self)->hoveredItem = 8;
            Unlock(self);
        }
    } else if (((CMusicGame *) self)->recordState == 8) {
        if (((CMusicGame *) self)->stylusFlags & 2) {
            if (Stylus_FindRect(gStylus, *(A16 *) (self + 0x8da), data_0212564c, 0x27, &hitIndex) != 0) {
                Lock(self);
                if (hitIndex == 4) {
                    CMusicGame_SetState(self, 0, 0);
                } else if (((CMusicGame *) self)->gameMode == 0 || hitIndex == 0 || hitIndex == 1 || hitIndex == 2 ||
                           (hitIndex >= 0x1a && hitIndex < 0x27)) {
                    n = data_021255b0[hitIndex];
                    if (n < 0xd) {
                        Lock(self);
                        Sound_Play(0x15a);
                        Unlock(self);
                        CMusicGame_SetState(self, 9, n);
                    }
                }
                Unlock(self);
            }
        }
    } else if (((CMusicGame *) self)->recordState == 9) {
        f4 = ((CMusicGame *) self)->stylusFlags & 4;
        if ((f4 != 0 && (((CMusicGame *) self)->mixerFlags & 0x80)) || (((CMusicGame *) self)->unk_8D8 & 0x2fff)) {
            Lock(self);
            Sound_Play(0x15a);
            CMusicGame_SetState(self, 0, 0);
            Unlock(self);
        } else if (f4 != 0) {
            ((CMusicGame *) self)->mixerFlags |= 0x80;
        }
    } else if (((CMusicGame *) self)->recordState == 10) {
        CMusicGame_UpdateSavePrompt(self);
    } else {
        if (Stylus_FindRect(gStylus, *(A16 *) (self + 0x8da), data_0212564c, 0x27, &hitIndex) == 0) {
            hitIndex = 0x27;
        }
        flags = ((CMusicGame *) self)->stylusFlags;
        if (flags & 2) {
            if ((((CMusicGame *) self)->gameMode == 0 && ((((CMusicGame *) self)->recordState != 5 && hitIndex < 7) ||
                                                          (((CMusicGame *) self)->recordState == 5 && hitIndex == 6))) ||
                (((CMusicGame *) self)->gameMode == 1 &&
                 (hitIndex == 0 || hitIndex == 1 ||
                  (((CMusicGame *) self)->recordState == 0 && (hitIndex == 4 || hitIndex == 2))))) {
                ((CMusicGame *) self)->pressedButton  = hitIndex;
                ((CMusicGame *) self)->releasedButton = hitIndex;
            }
        } else if ((flags & 4) == 0 && ((CMusicGame *) self)->pressedButton != 0x27) {
            ((CMusicGame *) self)->releasedButton = hitIndex;
        }
        f4 = ((CMusicGame *) self)->stylusFlags & 4;
        if (f4 != 0 && ((CMusicGame *) self)->recordState == 2 &&
            ((CMusicGame *) self)->releasedButton == ((CMusicGame *) self)->pressedButton &&
            ((CMusicGame *) self)->releasedButton <= 1) {
            Lock(self);
            CMusicGame_SetState(self, 0, 0);
            if (((CMusicGame *) self)->mixerRecordLength != 0 || ((CMusicGame *) self)->keyboardRecordLength != 0) {
                CMusicGame_SetState(self, 0xa, 0);
            }
            Unlock(self);
        } else {
            state = ((CMusicGame *) self)->recordState;
            switch (state) {
                case 5:
                    Lock(self);
                    if (((CMusicGame *) self)->requestFlags & 2) {
                        MIC_StopAutoSampling();
                        ((CMusicGame *) self)->requestFlags &= ~2;
                        CMusicGame_SetState(self, 0, 0);
                    } else if ((((CMusicGame *) self)->stylusFlags & 4) &&
                               ((CMusicGame *) self)->releasedButton == ((CMusicGame *) self)->pressedButton &&
                               ((CMusicGame *) self)->releasedButton != 0x27 && MIC_StopAutoSampling() == 0) {
                        ((CMusicGame *) self)->instrumentType = 5;
                        CMusicGame_SetState(self, 0, 0);
                    }
                    Unlock(self);
                    break;
                case 6:
                    break;
                default:
                    if (f4 != 0 && ((CMusicGame *) self)->releasedButton == ((CMusicGame *) self)->pressedButton) {
                        switch (((CMusicGame *) self)->releasedButton) {
                            case 0:
                                if (state != 0) {
                                    if (state == 1) {
                                        Lock(self);
                                        CMusicGame_SetState(self, 0, 0);
                                        Unlock(self);
                                    }
                                } else {
                                    Lock(self);
                                    CMusicGame_SetState(self, 1, 0);
                                    Unlock(self);
                                }
                                break;
                            case 1:
                                if (state == 0) {
                                    Lock(self);
                                    CMusicGame_SetState(self, 2, 0);
                                    Unlock(self);
                                }
                                break;
                            case 6:
                                if (state == 0) {
                                    Lock(self);
                                    CMusicGame_SetState(self, 5, 0);
                                    Unlock(self);
                                }
                                break;
                            case 5:
                                if (state == 0) {
                                    Lock(self);
                                    songEntry                             = &data_0212558c[((CMusicGame *) self)->songIndex];
                                    ((CMusicGame *) self)->songDataId     = songEntry->a;
                                    ((CMusicGame *) self)->songNameText   = songEntry->b;
                                    ((CMusicGame *) self)->tempo          = ((CMusicGame *) self)->songTempo;
                                    ((CMusicGame *) self)->trackMask      = 0xff;
                                    ((CMusicGame *) self)->instrumentType = 1;
                                    ((CMusicGame *) self)->filterSlider1  = 0xd;
                                    ((CMusicGame *) self)->filterSlider2  = 0;
                                    ((CMusicGame *) self)->patternIndex   = 0;
                                    Music_SetSlotTempo((((CMusicGame *) self)->player)[0x3b], ((CMusicGame *) self)->tempo);
                                    t = ((CMusicGame *) self)->filterSlider1;
                                    if (t < 0xd) {
                                        b = t * t * 0x2c + 0x200;
                                        a = 3;
                                    } else if (t > 0xd) {
                                        b = (t - 0xc) * 0x64;
                                        a = 4;
                                    } else {
                                        SoundFilter_MakeNone(&v34);
                                        Sound_SetOutputFilter(v34);
                                        goto unlock5;
                                    }
                                    SoundFilter_MakeParams(&v40, a, 0x8000, b, ((CMusicGame *) self)->filterSlider2 + 1);
                                    Sound_SetOutputFilter(v40);
                                unlock5:
                                    Unlock(self);
                                }
                                break;
                            case 3:
                                if (state == 0) {
                                    Lock(self);
                                    Sound_Play(0x15a);
                                    Unlock(self);
                                    CMusicGame_SetState(self, 7, 0);
                                }
                                break;
                            case 4:
                                if (state == 0) {
                                    CMusicGame_SetState(self, 8, 0);
                                }
                                break;
                            case 2:
                                if (state == 0) {
                                    q = (u8 *) gGame->menuTop;
                                    if ((q != NULL ? *(s32 *) (q + 4) : 0x32) == 2) {
                                        Game_OpenMenu(((s32) gGame), 0xc, 1, 0, 0, 0);
                                        if (gScreen == 0) {
                                            gScreen = 1;
                                        } else {
                                            gScreen = 0;
                                        }
                                        Actor_SendMessage((s32) gWorld->player, 2, 0, 0);
                                        if (gScreen == 0) {
                                            gScreen = 1;
                                        } else {
                                            gScreen = 0;
                                        }
                                    }
                                }
                                break;
                        }
                    }
                    break;
            }
        }
        if (((CMusicGame *) self)->stylusFlags & 4) {
            ((CMusicGame *) self)->releasedButton = 0x27;
            ((CMusicGame *) self)->pressedButton  = ((CMusicGame *) self)->releasedButton;
        }
    }
    CMusicGame_UpdateSprites(self);
    CMusicGame_UpdatePulseColors(self);
}
