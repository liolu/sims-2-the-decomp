/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void TexPalette_Ctor(u8 *p, s32 v);
void TexImage_Load(u8 *a, s32 v);

/* Builds a texture image (0x24 bytes), empty if fileId is 0xFFFF, otherwise loaded from that file. */
void *TexImage_Ctor(u8 *arg0, s32 fileId) {
    *(s32 *) arg0 = 0;
    TexPalette_Ctor(arg0 + 4, 0xFFFF);
    ((TexImage *) arg0)->fileId = 0xFFFF;
    ((TexImage *) arg0)->loaded = 0;
    if (fileId != 0xFFFF) {
        TexImage_Load(arg0, fileId);
    }
    return arg0;
}
