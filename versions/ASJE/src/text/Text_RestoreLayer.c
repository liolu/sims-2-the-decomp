/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct S {
    s32 a, b, c, d, e;
    u8 pad[0x44 - 0x14];
} S;
extern s32 gScreen;
extern S data_0213da98[];
extern S gTextLayers[];

/* Restores the map, tiles and colour mode of the text layer saved by Text_SaveLayer. */
void Text_RestoreLayer(void) {
    s32 i            = gScreen;
    gTextLayers[i].a = data_0213da98[i].a;
    gTextLayers[i].b = data_0213da98[i].b;
    gTextLayers[i].c = data_0213da98[i].c;
    gTextLayers[i].d = data_0213da98[i].d;
    gTextLayers[i].e = data_0213da98[i].e;
}
