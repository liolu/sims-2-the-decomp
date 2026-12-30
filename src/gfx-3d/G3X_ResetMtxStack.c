/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

s32 G3X_GetMtxStackLevelPV(s32 *);
s32 G3X_GetMtxStackLevelPJ(s32 *);

/* geometry engine matrix registers at 0x04000440 */
typedef struct Func020f7fe8MtxRegs {
    s32 mode;     /* 0x00 */
    s32 push;     /* 0x04 */
    s32 pop;      /* 0x08 */
    s32 store;    /* 0x0C */
    s32 restore;  /* 0x10 */
    s32 identity; /* 0x14 */
} Func020f7fe8MtxRegs;

/* Empties the matrix stacks and reloads identity. */
void G3X_ResetMtxStack(void) {
    s32 pvLevel;
    s32 pjLevel;

    *(volatile s32 *) REG_GXSTAT |= 0x8000;
    do {

    } while (G3X_GetMtxStackLevelPV(&pvLevel) != 0);
    do {

    } while (G3X_GetMtxStackLevelPJ(&pjLevel) != 0);
    ((volatile Func020f7fe8MtxRegs *) REG_MTX_MODE)->mode     = 3;
    ((volatile Func020f7fe8MtxRegs *) REG_MTX_MODE)->identity = 0;
    ((volatile Func020f7fe8MtxRegs *) REG_MTX_MODE)->mode     = 0;
    if (pjLevel != 0) {
        ((volatile Func020f7fe8MtxRegs *) REG_MTX_MODE)->pop = pjLevel;
    }
    ((volatile Func020f7fe8MtxRegs *) REG_MTX_MODE)->mode     = 2;
    ((volatile Func020f7fe8MtxRegs *) REG_MTX_MODE)->pop      = pvLevel;
    ((volatile Func020f7fe8MtxRegs *) REG_MTX_MODE)->identity = 0;
}
