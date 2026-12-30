/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    s32 Int() const {
        return v >> 12;
    }
};

struct Sprite {
    u16 *tiles;
    u8 w;
    u8 h;
};

/* Created by ArcadeCopter_Enter; ArcadeCopter_UpdateDrop updates it */
struct AimScreen {
    u8 *owner;
    s32 state;
    s32 anim;
    Fx32 x;
    Fx32 y;
    Fx32 speedX;
    Fx32 speedY;
    Fx32 shotX;
    Fx32 shotY;
    Fx32 targetX;
    s32 map;
    Fx32 mapX;
    Fx32 mapY;
    s32 frame;
    s32 frameEnd;
    s32 level;
    s32 height;
    s32 shotHeight;
    s32 score;
    s32 best;
    s32 shots;
    u8 hits[5];
};

extern "C" {
extern AimScreen *gArcadeCopter;
extern u8 *gArcadeCopterImage;
extern u8 *data_0213f928;
extern const char data_02135018[];
extern const char data_02135020[];
extern const u16 data_02126110[];
extern const u16 data_02126094[];
extern const u16 data_021260c8[];
extern const u16 data_021260d4[];
extern const s32 data_0212616c[];
extern const Sprite data_02126098;
extern const Sprite data_021260a0;
extern const Sprite data_021260b0;
extern const Sprite data_021260b8;
extern const Sprite data_021260c0;
extern const Sprite data_02126138[];

void sprintf(char *buf, const char *fmt, s32 value);
u8 Text_GetLanguage(void);
void ArcadeCopter_DrawTile(s32 tile, s32 x, s32 y);
void ArcadeCopter_DrawTileMasked(s32 tile, s32 x, s32 y);
}

static inline s32 LevelIndex() {
    return gArcadeCopter->level - 1;
}

static inline void DrawTile(s32 tile, s32 x, s32 y) {
    u8 *src = data_0213f928 + tile * 0x40;
    s32 i;

    for (i = y; i < y + 8; i++) {
        u8 *dst = gArcadeCopterImage + i * 0x80 + x;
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
    u8 *src = data_0213f928 + tile * 0x40;
    s32 i;

    for (i = y; i < y + 8; i++) {
        u8 *dst = gArcadeCopterImage + i * 0x80 + x;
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
            DrawTile(tiles[idx], x + i * 8, y + j * 8);
        }
    }
}

static inline void DrawSpriteClipped(const Sprite *s, s32 frame, s32 x, s32 y) {
    u16 *tiles = s->tiles + s->h * (frame * s->w);
    s32 i;
    s32 j;

    for (j = 0; j < s->h; j++) {
        for (i = 0; i < s->w; i++) {
            u32 idx = i + j * s->w;
            ArcadeCopter_DrawTile(tiles[idx], x + i * 8, y + j * 8);
        }
    }
}

static inline void DrawSpriteClippedMasked(const Sprite *s, s32 x, s32 y) {
    u16 *tiles = s->tiles;
    s32 j;
    s32 i;

    for (j = 0; j < s->h; j++) {
        for (i = 0; i < s->w; i++) {
            u32 idx = i + j * s->w;
            ArcadeCopter_DrawTileMasked(tiles[idx], x + i * 8, y + j * 8);
        }
    }
}

/* Draws the Copter arcade game: score, record, results of the 5 drops, level, height, speed, helicopter, cart,
 * falling character and cloud. */
extern "C" void ArcadeCopter_Draw(void) {
    char digits[12];
    s32 i;

    sprintf(digits, data_02135018, gArcadeCopter->score);
    for (i = 0; i < 5; i++) {
        DrawTile(data_02126110[digits[i] - '0'], i * 8, 0);
    }
    sprintf(digits, data_02135018, gArcadeCopter->best);
    for (i = 0; i < 5; i++) {
        DrawTile(data_02126110[digits[i] - '0'], 0x58 + i * 8, 0);
    }
    for (i = 0; i < gArcadeCopter->shots; i++) {
        DrawTile(data_02126094[gArcadeCopter->hits[i]], 0x2c + i * 8, 0);
    }

    if (Text_GetLanguage() == 1) {
        DrawTile(0x60, 0, 8);
        DrawTile(0x61, 8, 8);
    } else {
        DrawTile(0x65, 0, 8);
        DrawTile(0x65, 8, 8);
    }
    DrawTile(0x66, 0x10, 8);
    if (gArcadeCopter->level > 9) {
        DrawTile(0x65, 0x18, 8);
    } else {
        DrawTile(data_02126110[gArcadeCopter->level], 0x18, 8);
    }

    if (Text_GetLanguage() == 1) {
        DrawTile(0x62, 0x2c, 8);
        DrawTile(0x63, 0x34, 8);
    } else {
        DrawTile(0x65, 0x2c, 8);
        DrawTile(0x65, 0x34, 8);
    }
    DrawTile(0x66, 0x3c, 8);
    sprintf(digits, data_02135020, gArcadeCopter->height);
    DrawTile(data_02126110[digits[0] - '0'], 0x44, 8);
    DrawTile(data_02126110[digits[1] - '0'], 0x4c, 8);

    if (Text_GetLanguage() == 1) {
        DrawTile(0x64, 0x60, 8);
        DrawTile(0x63, 0x68, 8);
    } else {
        DrawTile(0x65, 0x60, 8);
        DrawTile(0x65, 0x68, 8);
    }
    DrawTile(0x66, 0x70, 8);
    s32 speed = data_0212616c[LevelIndex()] + 1;
    DrawTile(data_02126110[speed], 0x78, 8);

    switch (gArcadeCopter->state) {
        case 2:
            DrawSpriteClipped(&data_02126098, gArcadeCopter->anim, gArcadeCopter->targetX.Int(), 0x70);
            break;
        case 4:
            if (gArcadeCopter->frame >= 6) {
                DrawSpriteClipped(&data_021260a0, 0, gArcadeCopter->targetX.Int(), 0x70);
            } else {
                DrawSpriteClipped(&data_021260c0, gArcadeCopter->anim, gArcadeCopter->targetX.Int(), 0x70);
            }
            break;
        case 5:
            if (gArcadeCopter->frame >= 6) {
                DrawSpriteClipped(&data_021260b0, 0, gArcadeCopter->targetX.Int(), 0x70);
            } else {
                DrawSpriteClipped(&data_021260c0, gArcadeCopter->anim, gArcadeCopter->targetX.Int(), 0x70);
            }
            break;
        default:
            DrawSpriteClipped(&data_021260c0, gArcadeCopter->anim, gArcadeCopter->targetX.Int(), 0x70);
            break;
    }

    DrawSprite(&data_021260b8, gArcadeCopter->anim, gArcadeCopter->x.Int(), gArcadeCopter->y.Int());

    switch (gArcadeCopter->state) {
        case 0:
            DrawTileMasked(0xb, gArcadeCopter->shotX.Int(), gArcadeCopter->shotY.Int());
            break;
        case 1:
            if (gArcadeCopter->frame >= 5) {
                gArcadeCopter->frame = 0;
            }
            DrawTileMasked(data_021260c8[gArcadeCopter->frame], gArcadeCopter->shotX.Int(), gArcadeCopter->shotY.Int());
            break;
        case 3:
        case 4:
        case 5:
            if (gArcadeCopter->frame >= 6) {
                DrawTileMasked(data_021260d4[5], gArcadeCopter->shotX.Int(), gArcadeCopter->shotY.Int());
            } else {
                DrawTileMasked(data_021260d4[gArcadeCopter->frame], gArcadeCopter->shotX.Int(), gArcadeCopter->shotY.Int());
            }
            break;
    }

    if (gArcadeCopter->map >= 0) {
        DrawSpriteClippedMasked(&data_02126138[gArcadeCopter->map], gArcadeCopter->mapX.Int(), gArcadeCopter->mapY.Int());
    }

    if (gArcadeCopter->frameEnd != 0) {
        gArcadeCopter->frame++;
    }
    gArcadeCopter->anim++;
    if (gArcadeCopter->anim >= 3) {
        gArcadeCopter->anim = 0;
    }
}
