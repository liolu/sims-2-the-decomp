/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK TexPalette_Release(void *);
M2C_UNK TexPalette_Dtor(void *);

/* Destructor of a texture image: clears all its fields and its palette, without releasing the files. */
void *TexImage_Dtor(void *arg0) {
    if (((TexImage *) arg0)->loaded != 0) {
        TexPalette_Release((u8 *) arg0 + 4);
    }
    ((TexImage *) arg0)->width  = 0;
    ((TexImage *) arg0)->height = 0;
    ((TexImage *) arg0)->format = 0;
    ((TexImage *) arg0)->unk_1B = 0;
    ((TexImage *) arg0)->unk_1E = 0;
    ((TexImage *) arg0)->unk_1F = 0;
    *(s32 *) arg0               = 0;
    ((TexImage *) arg0)->fileId = 0xFFFF;
    ((TexImage *) arg0)->loaded = 0;
    TexPalette_Dtor((u8 *) arg0 + 4);
    return arg0;
}
