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
    void *p1c;
} Sub;

typedef struct {
    Sub s[2];
} Ent;

typedef struct {
    s32 cur;
    u8 pad4[4];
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

extern G gTextContexts[2];
extern Ent data_0213d8a8[9];
extern s32 gScreen;
void RomBin_Unload(u16);
void Font_Load(s32, s32);

/* Selects font fontId (0 to 8), ink colour inkColor and background colour paperColor (-1 = transparent) for the
 * current screen. */
void Text_SetFont(s32 fontId, s32 inkColor, s32 paperColor) {
    G *g;
    s32 cur;
    Ent *e;
    Sub *f;
    Sub *f2;

    g = gTextContexts;
    g += gScreen;
    cur = g->cur;
    if (fontId != cur) {
        if (cur != 9) {
            f = &data_0213d8a8[cur].s[0];
            if (f->cnt != 0) {
                f->cnt--;
                RomBin_Unload(f->id);
                if (f->cnt == 0) {
                    f->a   = 0;
                    f->c   = 0;
                    f->b8  = 0;
                    f->e   = 0;
                    f->p10 = 0;
                    f->p18 = 0;
                    f->p14 = 0;
                    f->p1c = 0;
                    f->p4  = 0;
                }
            }
            cur = gTextContexts[gScreen].cur;
            cur *= 0x40; /* sizeof(Ent) */
            e  = (Ent *) (cur + (s32) data_0213d8a8);
            f2 = &e->s[1];
            if (f2->cnt != 0) {
                f2->cnt--;
                RomBin_Unload(f2->id);
                if (f2->cnt == 0) {
                    f2->a   = 0;
                    f2->c   = 0;
                    f2->b8  = 0;
                    f2->e   = 0;
                    f2->p10 = 0;
                    f2->p18 = 0;
                    f2->p14 = 0;
                    f2->p1c = 0;
                    f2->p4  = 0;
                }
            }
        }
        gTextContexts[gScreen].cur = fontId;
        Font_Load(fontId, 0);
        Font_Load(fontId, 1);
    }
    gTextContexts[gScreen].a = &data_0213d8a8[fontId].s[0];
    gTextContexts[gScreen].b = &data_0213d8a8[fontId].s[1];
    gTextContexts[gScreen].n = gTextContexts[gScreen].b->e;
    if (gTextContexts[gScreen].mode == 1) {
        gTextContexts[gScreen].x = inkColor;
        gTextContexts[gScreen].y = 0;
    } else {
        gTextContexts[gScreen].x = inkColor & 0xf;
        gTextContexts[gScreen].y = (inkColor >> 4) << 12;
    }
    gTextContexts[gScreen].z = paperColor;
}
