/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *gState;
extern s32 data_0213e5b4;

void Hotel_StartFurnace(void *);
void State_SetFlag(u8 *, s32, s32);
void CInteractableFurnace_UpdateActions(void *);

typedef struct {
    u8 pad0[8];
    s32 f8;
    s32 fc;
    u8 keys[16];
} Obj;

/* Nuclear furnace: 0x37 adds a rod, 0x38 fills up to 6 (State+0x44C0, stock State+0x24), 0x39 recharges the
 * detector for one rod. */
s32 CInteractableFurnace_DoAction(Obj *self, s32 actionIndex) {
    u8 *state = gState;
    u8 c      = self->keys[actionIndex];
    s32 *p    = (s32 *) (state + 0x44c0);
    u8 *cnt   = state + 0x24;
    s32 rem   = 6 - *(s32 *) (state + 0x44c0);

    switch (c) {
        case '7':
            (*p)++;
            *cnt -= 1;
            Hotel_StartFurnace(state + 0x41f8);
            State_SetFlag(gState, 3, 1);
            break;
        case '8':
            *p = 6;
            *cnt -= rem;
            Hotel_StartFurnace(state + 0x41f8);
            State_SetFlag(gState, 3, 1);
            break;
        case '9':
            (*p)--;
            *(s32 *) (state + 0x41dc) = data_0213e5b4;
            break;
    }
    self->f8 = 0;
    self->fc = 0;
    CInteractableFurnace_UpdateActions(self);
    return 4;
}
