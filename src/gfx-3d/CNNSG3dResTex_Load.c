/* compiler: 1.2/sp2p3 */
#include "classes.h"
/* Initialises a helper object whose +0x14 field points to a sub-object: three lookups,
   optional callbacks through global function pointers, then bookkeeping and a flag byte at +0x10. */

extern u8 gAllocTexVramFunc;
extern u8 data_02138a6c;
extern u8 gAllocPlttVramFunc;

void *NNS_G3dTexGetRequiredSize(void *p);
void *NNS_G3dTex4x4GetRequiredSize(void *p);
void *NNS_G3dPlttGetRequiredSize(void *p);
void NNS_G3dTexSetTexKey(void *p, void *a, void *b);
void NNS_G3dPlttSetPlttKey(void *p, void *a);
void NNS_G3dTexLoad(void *p, s32 f);
void NNS_G3dPlttLoad(void *p, s32 f);
void CNNSG3dResTex_QueueUpload(u8 *obj);

/* Reserves VRAM for a model's textures and palettes and copies them; a non-zero arg1 copies immediately, otherwise
 * it queues. Returns 0 if there is no room. */
s32 CNNSG3dResTex_Load(CNNSG3dResTex *self, s32 arg1) {
    void *texSize;
    void *tex4x4Size;
    void *plttSize;
    s32 is4color;

    if (self->resTex != 0) {
        texSize    = NNS_G3dTexGetRequiredSize(self->resTex);
        tex4x4Size = NNS_G3dTex4x4GetRequiredSize(self->resTex);
        plttSize   = NNS_G3dPlttGetRequiredSize(self->resTex);
        if (texSize != 0) {
            self->texKey = ((void *(*) (void *, s32, s32)) * (void **) &gAllocTexVramFunc)(texSize, 0, 0);
            if (self->texKey == 0) {
                return 0;
            }
        }
        if (tex4x4Size != 0) {
            self->tex4x4Key = ((void *(*) (void *, s32, s32)) * (void **) &gAllocTexVramFunc)(tex4x4Size, 1, 0);
            if (self->tex4x4Key == 0) {
                if (texSize != 0) {
                    ((void (*)(void *)) * (void **) &data_02138a6c)(self->texKey);
                }
                return 0;
            }
        }
        if (plttSize != 0) {
            is4color = *(u16 *) ((u8 *) self->resTex + 0x20);
            is4color &= 0x8000;
            is4color      = (u8) is4color;
            self->plttKey = ((void *(*) (void *, s32, s32)) * (void **) &gAllocPlttVramFunc)(plttSize, is4color, 0);
            if (self->plttKey == 0) {
                if (texSize != 0) {
                    ((void (*)(void *)) * (void **) &data_02138a6c)(self->texKey);
                }
                if (tex4x4Size != 0) {
                    ((void (*)(void *)) * (void **) &data_02138a6c)(self->tex4x4Key);
                }
                return 0;
            }
        }
        NNS_G3dTexSetTexKey(self->resTex, self->texKey, self->tex4x4Key);
        NNS_G3dPlttSetPlttKey(self->resTex, self->plttKey);
        if (arg1 != 0) {
            NNS_G3dTexLoad(self->resTex, 1);
            NNS_G3dPlttLoad(self->resTex, 1);
        } else {
            CNNSG3dResTex_QueueUpload(((u8 *) self));
        }
    }
    *((u8 *) &self->loaded) = 1;
    return 1;
}
