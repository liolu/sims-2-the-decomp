/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 *tiles;
    u8 w;
    u8 h;
} Sprite;

typedef struct {
    s32 x0;
    s32 state;
    s32 x;
    s32 y;
    s32 velX;
    s32 velY;
    s32 timer;
    s32 frame;
    s32 score;
    s32 best;
    s32 sound;
} Game;

extern Game *gArcadePool;
extern u8 *data_0213e204;
extern u8 *data_0213e1fc;
extern const char data_021349c8[];
extern const u16 data_02124958[];
extern const u16 data_02124948[];
extern const u16 data_02124924[];
extern const Sprite data_02124928;
extern const Sprite data_02124930;
extern const Sprite data_02124940;

void sprintf(char *, const char *, s32);
s32 FX_ModS32(s32, s32);
s32 Sound_Play(s32);
void Sound_Stop(s32);

static inline s32 ToInt(s32 v) {
    return v >> 12;
}

static inline void DrawTile(s32 tile, s32 x, s32 y) {
    u8 *src = data_0213e1fc + tile * 0x40;
    s32 i;

    for (i = y; i < y + 8; i++) {
        u8 *dst = data_0213e204 + i * 0x80 + x;
        *dst++  = *src++;
        *dst++  = *src++;
        *dst++  = *src++;
        *dst++  = *src++;
        *dst++  = *src++;
        *dst++  = *src++;
        *dst++  = *src++;
        *dst++  = *src++;
    }
}

static inline void DrawTileMasked(s32 tile, s32 x, s32 y) {
    u8 *src = data_0213e1fc + tile * 0x40;
    s32 i;

    for (i = y; i < y + 8; i++) {
        u8 *dst = data_0213e204 + i * 0x80 + x;
        s32 j;
        for (j = x; j < x + 8; j++) {
            if (*src != 0) {
                *dst = *src;
            }
            src++;
            dst++;
        }
    }
}

static inline void DrawSprite(const Sprite *s, s32 frame, s32 x, s32 y) {
    u16 *tiles = s->tiles + s->h * (frame * s->w);
    s32 i;
    s32 j;

    for (j = 0; j < s->h; j++) {
        for (i = 0; i < s->w; i++) {
            u32 idx = i + j * s->w;
            DrawTileMasked(tiles[idx], x + i * 8, y + j * 8);
        }
    }
}

/* Draws Deluxe Pool: 5-digit score and record, pool edge, animated background and the character by state (still,
 * left, right); sound 0x116 while moving. */
void ArcadePool_Draw(void) {
    char digits[12];
    s32 i;
    s32 borderX;
    s32 borderY;
    s32 y;
    s32 x;
    s32 waterTile;

    sprintf(digits, data_021349c8, gArcadePool->score);
    for (i = 0; i < 5; i++) {
        DrawTile(data_02124958[digits[i] - '0'], i * 8, 0);
    }
    sprintf(digits, data_021349c8, gArcadePool->best);
    for (i = 0; i < 5; i++) {
        DrawTile(data_02124958[digits[i] - '0'], 0x58 + i * 8, 0);
    }
    DrawTile(data_02124948[0], 0, 8);
    DrawTile(data_02124948[1], 0x78, 8);
    DrawTile(data_02124948[2], 0, 0x78);
    DrawTile(data_02124948[3], 0x78, 0x78);
    for (borderX = 8; borderX < 0x78; borderX += 8) {
        DrawTile(data_02124948[4], borderX, 8);
        DrawTile(data_02124948[5], borderX, 0x78);
    }
    for (borderY = 0x10; borderY < 0x78; borderY += 8) {
        DrawTile(data_02124948[7], 0, borderY);
        DrawTile(data_02124948[6], 0x78, borderY);
    }
    waterTile = data_02124924[(gArcadePool->timer >> 3) & 1];
    for (y = 0x10; y < 0x78; y += 8) {
        for (x = 8; x < 0x78; x += 8) {
            DrawTile(waterTile, x, y);
        }
    }
    switch (gArcadePool->state) {
        case 0:
            DrawSprite(&data_02124928, (gArcadePool->frame >> 3) & 1, ToInt(gArcadePool->x), ToInt(gArcadePool->y));
            break;
        case 1:
            DrawSprite(&data_02124930, FX_ModS32(gArcadePool->frame >> 2, 3), ToInt(gArcadePool->x), ToInt(gArcadePool->y));
            break;
        case 2:
            DrawSprite(&data_02124940, FX_ModS32(gArcadePool->frame >> 2, 3), ToInt(gArcadePool->x), ToInt(gArcadePool->y));
            break;
    }
    if (gArcadePool->state != 0 && !(gArcadePool->frame & 0x3f)) {
        gArcadePool->sound = Sound_Play(0x116);
        return;
    }
    if (gArcadePool->state == 0 && gArcadePool->sound != -1) {
        Sound_Stop(gArcadePool->sound);
        gArcadePool->sound = -1;
    }
}
