/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[16];
} T32;
typedef struct {
    u16 a;
} S16;
typedef struct {
    u16 a, b, c;
} T6;
typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u8 c, at;
} Ch;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u8 e;
    void *f;
    void *g;
} Job;

void SoundMixer_SetSfxVolume(s32);
void Bg_ClearLayerWithTile(s32, s32);
void CMusicGame_TrimRecording(u8 *, s32, s32);
void CMusicGame_StartPlayback(u8 *, s32);
void Bg_DrawTileFrame(s32, s32, s32, s32, s32, s32, s32);
void Text_SetLayer(S16);
void Text_SetFont(s32, s32, s32);
s32 Text_GetString(u16);
s32 Text_DrawWrapped(s32, s32, s32, s32, s32, s32);
void Mem_Set(s32, s32, s32);
s32 MIC_StartAutoSampling(Job *);
s32 Text_DrawLine(s32, s32, s32, s32, s32);
void CMusicGame_OnMicFinished(void);
extern u16 data_02125088;
extern u8 data_02134a10[];
extern A16 data_021250b8[];
extern A16 data_02125104[];
extern u8 data_021349d0[];

static inline void Reset(u8 *arg0) {
    u8 *p;
    s32 i;
    *(u8 **) (*(u8 **) (arg0 + 0x99c) + 0x14) = *(u8 **) (*(u8 **) (arg0 + 0x9a8) + 0x10);
    *(u16 *) (arg0 + 0x8e0)                   = **(u8 **) (*(u8 **) (arg0 + 0x99c) + 0x14) + 1;
    p                                         = *(u8 **) (arg0 + 0x99c);
    *(u8 **) (p + 0x14)                       = *(u8 **) (p + 0x14) + 1;
    arg0[0x8e6]                               = 0;
    arg0[0x8e9]                               = 0;
    i                                         = 0;
    do {
        p        = arg0 + i;
        p[0xa60] = 0xd;
        i++;
        p[0x8e3] = 0xd;
    } while (i < 3);
    arg0[0xa52] = arg0[0xa52] & ~0x50;
    arg0[0xa6c] = arg0[0xa6c] | 4;
}

/* Changes state +0xA55: 0 idle, 1 playback, 2 recording, 5 microphone, 7 song choice, 8 help, 9 help text
 * (helpTopic = topic), 10 save question. */
void CMusicGame_SetState(u8 *self, s32 newState, s32 helpTopic) {
    u8 oldState;
    s32 found;
    s32 i;
    s32 n;
    Ch *s;
    s32 j;
    s32 n2;
    Ch *s2;
    s32 za;
    s32 zb;
    s32 k;
    s32 y2;
    s32 i2;
    s32 x2;
    s32 za2;
    s32 zb2;
    s32 r;
    S16 bg;
    T6 choiceTexts;
    Job micParams;

    oldState    = self[0xa55];
    self[0xa55] = newState;
    switch (self[0xa55]) {
        case 0:
            if (oldState == 1 || oldState == 2) {
                if (oldState == 2) {
                    found = 0;
                    SoundMixer_SetSfxVolume(self[0xa5d]);
                    n = *(u16 *) (self + 0xa4c);
                    for (i = 0; i < n; i++) {
                        s = *(Ch **) (self + 0x94c);
                        if (s[i].c != 10) {
                            s[n].c                                                = 10;
                            (*(Ch **) (self + 0x94c))[*(u16 *) (self + 0xa4c)].at = 0;
                            found                                                 = 1;
                            break;
                        }
                    }
                    n2 = *(u16 *) (self + 0xa4e);
                    for (j = 0; j < n2; j++) {
                        s2 = *(Ch **) (self + 0x954);
                        if (s2[j].c != 10) {
                            s2[n2].c                                              = 10;
                            (*(Ch **) (self + 0x954))[*(u16 *) (self + 0xa4e)].at = 0;
                            found                                                 = 1;
                            break;
                        }
                    }
                    if (found == 0) {
                        *(u16 *) (self + 0xa4c) = 0;
                        *(u16 *) (self + 0xa4e) = 0;
                    }
                }
                Reset(self);
            } else if (oldState == 7 || oldState == 9 || oldState == 10 || oldState == 5) {
                Bg_ClearLayerWithTile(0, 0);
                Bg_ClearLayerWithTile(1, 0);
                if (oldState == 5) {
                    CMusicGame_TrimRecording(self, *(s32 *) (self + 0xa34), *(s32 *) (self + 0xa3c));
                }
            }
            self[0xa6c] = self[0xa6c] & ~8;
            break;
        case 1:
            switch (oldState) {
                case 0:
                    CMusicGame_StartPlayback(self, 1);
                    break;
                case 4:
                    self[0xa55] = 2;
                case 3:
                    CMusicGame_StartPlayback(self, 0);
                    break;
            }
            break;
        case 2:
            if (*(s32 *) (self + 8) == 0) {
                *(u16 *) (self + 0xa4c)      = 0;
                (*(u8 **) (self + 0x94c))[0] = 10;
                (*(u8 **) (self + 0x94c))[1] = 0;
            }
            *(u16 *) (self + 0xa4e)      = 0;
            (*(u8 **) (self + 0x954))[0] = 10;
            (*(u8 **) (self + 0x954))[1] = 0;
            *(u16 *) (self + 0x90E)      = *(u16 *) (self + 0x8E0);
            *(u8 *) (self + 0x910)       = *(u8 *) (self + 0x8E2);
            *(P2 *) (self + 0x911)       = *(P2 *) (self + 0x8E3);
            *(u8 *) (self + 0x913)       = *(u8 *) (self + 0x8E5);
            *(s8 *) (self + 0x914)       = *(s8 *) (self + 0x8E6);
            *(u8 *) (self + 0x915)       = *(u8 *) (self + 0x8E7);
            *(u8 *) (self + 0x916)       = *(u8 *) (self + 0x8E8);
            *(u8 *) (self + 0x917)       = *(u8 *) (self + 0x8E9);
            *(u8 *) (self + 0x918)       = *(u8 *) (self + 0x8EA);
            *(u8 *) (self + 0x919)       = *(u8 *) (self + 0x8EB);
            *(u8 *) (self + 0x91A)       = *(u8 *) (self + 0x8EC);
            *(u8 *) (self + 0x91B)       = *(u8 *) (self + 0x8ED);
            *(T32 *) (self + 0x91C)      = *(T32 *) (self + 0x8EE);
            SoundMixer_SetSfxVolume(0);
            CMusicGame_StartPlayback(self, 1);
            break;
        case 3:
        case 4:
            Reset(self);
            break;
        case 5:
            self[0xa6c] = self[0xa6c] | 8;
            Bg_DrawTileFrame(1, 1, 1, 5, 0x11, 0x14, 6);
            Text_SetLayer(*(S16 *) &data_02125088);
            Text_SetFont(3, 0, 0);
            Text_DrawWrapped(1, 0x30, 0x90, 0x90, Text_GetString(0x6e4), 0);
            Mem_Set(*(s32 *) (self + 0xa3c), 0, 0x14000);
            self[0xa6c] = self[0xa6c] & ~2;
            micParams.a = 3;
            micParams.b = *(s32 *) (self + 0xa3c);
            micParams.c = 0x14000;
            micParams.d = 0x105d;
            micParams.e = 0;
            micParams.f = CMusicGame_OnMicFinished;
            micParams.g = self;
            MIC_StartAutoSampling(&micParams);
            break;
        case 6:
            self[0xa6c] = self[0xa6c] | 8;
            Bg_DrawTileFrame(1, 1, 1, 5, 4, 0x15, 6);
            Text_SetLayer(*(S16 *) &data_02125088);
            Text_SetFont(3, 0, 0);
            Text_DrawWrapped(1, 0x30, 0x28, 0xa0, (s32) data_02134a10, 0);
            break;
        case 7:
            Bg_DrawTileFrame(1, 1, 1, 1, 2, 0xd, 0x14);
            Text_SetLayer(*(S16 *) &data_02125088);
            Text_SetFont(0, 0, 0);
            Text_DrawLine(1, 0xe, 0x16, Text_GetString(0x6e3), 0);
            za = 0;
            zb = 0;
            for (k = 0; k < self[0xa6b]; k++) {
                Text_SetFont(3, k == 8 ? 3 : za, zb);
                r = Text_GetString(data_021250b8[self[0xa63 + k]].b);
                Text_DrawLine(0x19 + k * 0x18, 0x12, 0x24 + k * 0x10, r, 0);
            }
            self[0xa5a] = 8;
            self[0xa59] = 8;
            self[0xa6c] = self[0xa6c] | 8;
            break;
        case 8:
            self[0xa6c] = self[0xa6c] | 8;
            break;
        case 9:
            Bg_DrawTileFrame(1, 1, 1, 1, 1, 0x1e, 0x16);
            Text_SetLayer(*(S16 *) &data_02125088);
            Text_SetFont(3, 0, 0);
            r = Text_DrawWrapped(0xa, 0x80, 0x18, 0xd0, Text_GetString(data_02125104[helpTopic].a), 1);
            Text_DrawWrapped(r, 0x18, 0x30, 0xd0, Text_GetString(data_02125104[helpTopic].b), 0);
            self[0xa52] = self[0xa52] & ~0x80;
            self[0xa6c] = self[0xa6c] | 8;
            break;
        case 10:
            Bg_DrawTileFrame(1, 1, 1, 2, 9, 0x1c, 6);
            bg = *(S16 *) &data_02125088;
            Text_SetLayer(bg);
            Text_SetFont(3, 0, 0);
            Text_DrawLine(0xa, 0x80, 0x50, Text_GetString(0x6e5), 1);
            y2          = 0x40;
            choiceTexts = *(T6 *) data_021349d0;
            Text_SetLayer(bg);
            i2  = 0;
            x2  = 0x46;
            za2 = 0;
            zb2 = 0;
            do {
                Text_SetFont(3, i2 == 3 ? 3 : za2, zb2);
                r  = Text_GetString(((u16 *) &choiceTexts)[i2]);
                y2 = Text_DrawLine(y2, x2, 0x60, r, 1);
                x2 += 0x3a;
                i2++;
            } while (i2 < 3);
            self[0xa5a] = 3;
            self[0xa59] = 3;
            Reset(self);
            self[0xa52] = self[0xa52] & ~0x80;
            self[0xa6c] = self[0xa6c] | 8;
            break;
    }
}
