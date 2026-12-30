/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct S {
    s32 a, b, c, d, e;
    u8 pad[0x44 - 0x14];
} S;
extern s32 gScreen;
extern S gTextLayers[];
extern S data_0213d740[];

/* Saves the map, tiles and colour mode of the text layer of the current screen. */
void Text_SaveLayer(void) {
    s32 i              = gScreen;
    data_0213d740[i].a = gTextLayers[i].a;
    data_0213d740[i].b = gTextLayers[i].b;
    data_0213d740[i].c = gTextLayers[i].c;
    data_0213d740[i].d = gTextLayers[i].d;
    data_0213d740[i].e = gTextLayers[i].e;
}
