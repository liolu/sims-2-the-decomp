/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 a, b;
} V2;
typedef struct {
    s32 a, b, c;
} V3;

void MTX_Identity44_(void *p);
void MTX_ScaleApply44(void *p, void *q, s32 a, s32 b, s32 c);
void Mtx_SetRotation(void *p, void *q);
void Mtx_TransformPoint44(void *out, void *p, void *q);

/* Recomputes the actor matrix if dirty (flag at +0x64), then moves the shape to its transformed position. */
void CShape_UpdateTransform(CShape *self, s32 dummy, u8 *localShape, u8 *actorXform) {
    V3 t;
    s32 x0[2];
    s32 x1[2];
    s32 *pa;
    u8 *xform = actorXform;

    if (xform[0x64] == 1) {
        xform[0x64] = 0;
        MTX_Identity44_(xform + 0x24);
        {
            V3 *q = (V3 *) (xform + 0x18);
            MTX_ScaleApply44(xform + 0x24, xform + 0x24, q->a, q->b, q->c);
        }
        Mtx_SetRotation(xform + 0x24, xform + 0xc);
        *(s32 *) (xform + 0x54) = *(s32 *) (xform + 0x0);
        *(s32 *) (xform + 0x58) = *(s32 *) (xform + 0x4);
        *(s32 *) (xform + 0x5c) = *(s32 *) (xform + 0x8);
    }
    Mtx_TransformPoint44(&t, xform + 0x24, localShape + 4);
    self->posX     = t.a;
    ((V2 *) x0)->a = t.b;
    self->posY     = ((V2 *) x0)->a;
    ((V2 *) x0)->b = t.c;
    self->posZ     = ((V2 *) x0)->b;
}
