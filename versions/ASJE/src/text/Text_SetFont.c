/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 id;
    u16 cnt;
    void *p4;
    u8 b8;
    u8 pad9;
    u16 a;
    u16 c;
    u8 e;
    u8 padf;
    void *p10;
    void *p14;
    void *p18;
} Sub;

typedef struct {
    Sub s[2];
} Ent;

typedef struct {
    u8 pad0[8];
    Sub *a;
    Sub *b;
    s32 x;
    s32 z;
    s32 y;
    s32 n;
    u8 pad20[0x10];
    s32 mode;
    u8 pad34[0x10];
} G;

extern G gTextContexts[];
extern Ent data_0213dc88[];
extern s32 gScreen;

/* Selects font fontId (0 to 8), ink colour inkColor and background colour paperColor (-1 = transparent) for the
 * current screen. */
void Text_SetFont(s32 fontId, s32 inkColor, s32 paperColor) {
    gTextContexts[gScreen].a = &data_0213dc88[fontId].s[0];
    gTextContexts[gScreen].b = &data_0213dc88[fontId].s[1];
    gTextContexts[gScreen].n = gTextContexts[gScreen].a->e;
    if (gTextContexts[gScreen].mode == 1) {
        gTextContexts[gScreen].x = inkColor;
        gTextContexts[gScreen].y = 0;
    } else {
        gTextContexts[gScreen].x = inkColor & 0xf;
        gTextContexts[gScreen].y = (inkColor >> 4) << 12;
    }
    gTextContexts[gScreen].z = paperColor;
}
