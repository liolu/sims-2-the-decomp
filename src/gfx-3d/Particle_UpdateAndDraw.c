/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern void NNS_G3dGlbSetBaseScale(void *p);
extern void NNS_G3dGlbSetBaseTrans(void *p);
extern void MI_Copy64B(void *a, void *b);
extern void Mtx_SetRotation(void *a, void *b);
extern void MTX_Copy44To33_(void *a, void *b);
extern void Model_DrawSingleShape(void *p);

extern u32 data_0213d700;
extern u8 **data_0213d6f0;
extern u8 gMtxIdentity;
extern u32 NNS_G3dGlb[];
extern u8 data_027e1ec8;

typedef s32 (*Fn)(u8 *);

/* Updates the emitters, advances every live particle, then draws it in 3D. */
void Particle_UpdateAndDraw(void) {
    u32 i;
    u32 matrix[17];
    Particle *particle;
    u8 *swapped;

    for (i = 0; i < data_0213d700;) {
        swapped = data_0213d6f0[i];
        if (((Fn) * (u32 *) (swapped + 0x3c))(swapped) != 0) {
            swapped                      = data_0213d6f0[i];
            data_0213d700                = data_0213d700 - 1;
            data_0213d6f0[i]             = data_0213d6f0[data_0213d700];
            data_0213d6f0[data_0213d700] = swapped;
        } else {
            ((u8 *) particle) = data_0213d6f0[i];
            NNS_G3dGlbSetBaseScale((u8 *) &particle->scale);
            NNS_G3dGlbSetBaseTrans(particle);
            MI_Copy64B(&gMtxIdentity, matrix);
            Mtx_SetRotation(matrix, (u8 *) &particle->rot);
            MTX_Copy44To33_(matrix, &data_027e1ec8);
            NNS_G3dGlb[0x3f] &= ~0xA4u;
            Model_DrawSingleShape((u8 *) particle->emitter + 0x48 + particle->textureIndex * 0xC0);
            i++;
        }
    }
}
