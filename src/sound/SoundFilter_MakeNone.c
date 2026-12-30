/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} S12;
void Mem_Set(void *p, s32 c, s32 n);

/* Fills outParams with filter settings of type 7, meaning no filter. */
void SoundFilter_MakeNone(S12 *outParams) {
    S12 t;
    Mem_Set(&t, 0, 12);
    ((u8 *) &t)[0] = 7;
    *outParams     = t;
}
