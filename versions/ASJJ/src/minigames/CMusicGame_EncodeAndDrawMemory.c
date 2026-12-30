/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Tok {
    u8 type;
    u8 arg;
} Tok;

typedef struct Hdr {
    u8 pad0[0x2e];
} Hdr;

typedef struct Obj {
    u8 pad0[8];
    s32 kind;
    u8 padC[0x8e0 - 0xc];
    Hdr cur;
    Hdr saved;
    u32 *bits;
    u8 pad940[0x94c - 0x940];
    Tok *text;
    u8 pad950[4];
    Tok *draw;
    u8 pad958[0xa4c - 0x958];
    u16 textLen;
    u16 drawLen;
    u8 padA50[2];
    u8 flags;
    u8 padA53[2];
    u8 mode;
    u8 padA56[6];
    u8 id;
    u8 padA5D[0xa6c - 0xa5d];
    u8 fA6C;
} Obj;

typedef struct Scr {
    u8 pad0[0xfc];
    u16 (*map)[32];
    u8 pad100[0x1d8 - 0x100];
} Scr;

extern s32 gScreen;
extern Scr gBgLayers[];

void MusicSong_EncodeMixer(u32 *bs, Tok *p, s32 n, u32 id, Hdr *hdr);
void MusicSong_EncodeKeyboard(u32 *bs, Tok *p, s32 n);
void CMusicGame_SetState(Obj *o, s32 mode, s32 arg);

void SoundMixer_Mix(void);

static inline void Lock(Obj *o) {
    if ((o->flags & 0x20) == 0) {
        o->flags |= 1;
    }
}

static inline void Unlock(Obj *o) {
    if (o->flags & 0x20) {
        return;
    }
    if (o->fA6C & 1) {
        o->flags &= ~8;
        o->flags |= 0x20;
        while ((o->flags & 8) == 0) {
            SoundMixer_Mix();
        }
        o->flags &= ~0x20;
        o->fA6C &= ~1;
    }
    o->flags &= ~1;
}

/* Encodes the recording into the bit stream +0x93C and draws the memory gauge from 0 to 108; limit 0x3E0 bytes
 * (0x40 for a ringtone), beyond which recording stops. */
void CMusicGame_EncodeAndDrawMemory(Obj *self) {
    s32 fill;
    u32 bitLimit;
    s32 byteLimit;
    s32 n;
    s32 i;
    s32 column;

    *self->bits = 0x80;
    if (self->textLen != 0 || self->drawLen != 0) {
        if (self->kind == 1) {
            byteLimit = 0x40;
        } else {
            byteLimit = 0x3e0;
            MusicSong_EncodeMixer(self->bits, self->text, self->textLen, self->id, &self->saved);
        }
        MusicSong_EncodeKeyboard(self->bits, self->draw, self->drawLen);
        bitLimit = byteLimit * 8;
        fill     = *self->bits * 108 / (bitLimit - 4);
        n        = self->textLen * 108 / 8128;
        if (n > fill) {
            fill = n;
        }
        n = self->drawLen * 108 / 16320;
        if (n > fill) {
            fill = n;
        }
        if (fill >= 108) {
            if (self->mode == 2) {
                Lock(self);
                CMusicGame_SetState(self, 10, 0);
                Unlock(self);
            }
            while (*self->bits > bitLimit) {
                if (self->textLen != 0) {
                    self->textLen--;
                    if (self->textLen != 0) {
                        self->text[self->textLen - 1].type = 10;
                        self->text[self->textLen - 1].arg  = 0;
                    }
                }
                if (self->drawLen != 0) {
                    self->drawLen--;
                    if (self->drawLen != 0) {
                        self->draw[self->drawLen - 1].type = 10;
                        self->draw[self->drawLen - 1].arg  = 0;
                    }
                }
                *self->bits = 0x80;
                if (self->kind != 1) {
                    MusicSong_EncodeMixer(self->bits, self->text, self->textLen, self->id, &self->saved);
                }
                MusicSong_EncodeKeyboard(self->bits, self->draw, self->drawLen);
            }
        }
    } else {
        if (self->kind != 1) {
            MusicSong_EncodeMixer(self->bits, self->text, self->textLen, self->id, &self->cur);
        }
        MusicSong_EncodeKeyboard(self->bits, self->draw, self->drawLen);
        fill = 0;
    }

    column = 0;
    n      = column++;

    gBgLayers[gScreen].map[14][4 + n] = gBgLayers[gScreen].map[24][fill < 3 ? fill : 3];
    for (i = (fill - 3) / 4; i > 0; i--) {
        gBgLayers[gScreen].map[14][4 + column++] = gBgLayers[gScreen].map[25][4];
    }
    if (fill == 108) {
        gBgLayers[gScreen].map[14][4 + column] = gBgLayers[gScreen].map[26][1];
        return;
    }
    if (fill >= 4 && fill < 107) {
        gBgLayers[gScreen].map[14][4 + column++] = gBgLayers[gScreen].map[25][(fill - 3) & 3];
    }
    while (column < 27) {
        gBgLayers[gScreen].map[14][4 + column++] = gBgLayers[gScreen].map[25][0];
    }
    gBgLayers[gScreen].map[14][4 + column] = gBgLayers[gScreen].map[26][0];
}
