/* compiler: 1.2/sp2p3  */
#include "m2c.h"
#include "nds_regs.h"

extern M2C_UNK gGxVramState;

/* Library function: initializes the VRAM bank allocation state. */
void GX_InitGXState(void) {
    M2C_FIELD(&gGxVramState, s16 *, 0)    = 0;
    M2C_FIELD(&gGxVramState, s16 *, 2)    = 0;
    M2C_FIELD(&gGxVramState, s16 *, 4)    = 0;
    M2C_FIELD(&gGxVramState, s16 *, 6)    = 0;
    M2C_FIELD(&gGxVramState, s16 *, 8)    = 0;
    M2C_FIELD(&gGxVramState, s16 *, 0xA)  = 0;
    M2C_FIELD(&gGxVramState, s16 *, 0xC)  = 0;
    M2C_FIELD(&gGxVramState, s16 *, 0xE)  = 0;
    M2C_FIELD(&gGxVramState, s16 *, 0x10) = 0;
    M2C_FIELD(&gGxVramState, s16 *, 0x12) = 0;
    M2C_FIELD(&gGxVramState, s16 *, 0x14) = 0;
    M2C_FIELD(&gGxVramState, s16 *, 0x16) = 0;
    M2C_FIELD(&gGxVramState, s16 *, 0x18) = 0;
    *(s32 *) REG_VRAMCNT_A                = 0;
    *(s8 *) REG_VRAMCNT_E                 = 0;
    *(s8 *) REG_VRAMCNT_F                 = 0;
    *(s8 *) REG_VRAMCNT_G                 = 0;
    *(s16 *) REG_VRAMCNT_H                = 0;
}
