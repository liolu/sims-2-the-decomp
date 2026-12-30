/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 lo : 14;
    u16 k : 2;
} Bf;

void CCreateASim_Threads_ApplyTop(void *arg0, void *arg1);
void CCreateASim_Threads_ApplyBottom(void *arg0, void *arg1);

/* Applies a 6-byte clothing piece according to the two high bits of +2: 0 = top, 1 = bottom. */
void CCreateASim_Threads_ApplyPiece(void *self, u8 *arg1) {
    switch (((Bf *) (arg1 + 2))->k) {
        case 0:
            CCreateASim_Threads_ApplyTop(self, arg1);
            break;
        case 1:
            CCreateASim_Threads_ApplyBottom(self, arg1);
            break;
    }
}
