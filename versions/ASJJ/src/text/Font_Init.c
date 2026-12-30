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

typedef struct {
    u16 id, b, c, d;
} FontId;

extern G gTextContexts[2];
extern Ent data_0213d8a8[9];
extern FontId data_0211e2c0[];
extern FontId gFontFiles[];
void Mem_Set(void *, s32, s32);

/* Clears the text state and loads the nine game fonts (files listed in table gFontFiles). */
void Font_Init(void) {
    u32 i;

    Mem_Set(gTextContexts, 0, 0x88);
    Mem_Set(data_0213d8a8, 0, 0x240);
    for (i = 0; i < 9; i++) {
        data_0213d8a8[i].s[0].id = data_0211e2c0[i].id;
        data_0213d8a8[i].s[1].id = gFontFiles[i].id;
    }
    gTextContexts[0].cur = 9;
    gTextContexts[1].cur = 9;
}
