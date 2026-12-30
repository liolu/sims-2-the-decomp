/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk020be320 {
    s32 unk0;
    void *a;
    void *b;
    void *c;
    u8 unk10;
    u8 unk11[3];
    s32 unk14;
} Unk020be320;

extern void (*data_02138a6c)(void *);
extern void (*gFreePlttVramFunc)(void *);

/* Frees the image's texture and palette in VRAM, forgets the source image and marks the object as not loaded. */
s32 CVRAMImage_Unload(Unk020be320 *self) {
    if (self->a != NULL) {
        data_02138a6c(self->a);
    }
    if (self->b != NULL) {
        data_02138a6c(self->b);
    }
    if (self->c != NULL) {
        gFreePlttVramFunc(self->c);
    }
    self->unk14 = 0;
    self->a     = NULL;
    self->b     = NULL;
    self->c     = NULL;
    self->unk10 = 0;
    return 1;
}
