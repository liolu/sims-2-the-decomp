/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk02011394 {
    u8 unk0[0x20E];
    u8 busy;
    u8 done;
} Unk02011394;

s32 G3X_GetBoxTestResult(s32 *);

/* Reads the result of the visibility test started on the 3D processor and records in +0x20F whether the door is
 * off screen. */
void CActorMapExit_ReadBoxTest(Unk02011394 *self) {
    s32 result;
    if (self->busy) {
        while (G3X_GetBoxTestResult(&result) != 0) {
        }
        self->busy = 0;
        if (result == 0) {
            self->done = 1;
            return;
        }
    }
    self->done = 0;
}
