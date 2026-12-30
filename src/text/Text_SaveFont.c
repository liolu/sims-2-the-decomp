/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct S {
    s32 a, b, c, d, e, f;
    u8 pad[0x44 - 0x18];
} S;
extern s32 gScreen;
extern S data_0213dbc0[];
extern S data_0213dc48[];

/* Saves the text font, colours and line height of the current screen in data_0213dbb8. */
void Text_SaveFont(void) {
    s32 i              = gScreen;
    data_0213dbc0[i].a = data_0213dc48[i].a;
    data_0213dbc0[i].b = data_0213dc48[i].b;
    data_0213dbc0[i].f = data_0213dc48[i].f;
    data_0213dbc0[i].c = data_0213dc48[i].c;
    data_0213dbc0[i].e = data_0213dc48[i].e;
    data_0213dbc0[i].d = data_0213dc48[i].d;
}
