/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

s32 G3X_GetMtxStackLevelPV(s32 *);
s32 G3X_GetMtxStackLevelPJ(s32 *);

/* Resets the matrix stacks and loads identity into the matrices. */
void G3X_InitMtxStack(void) {
    s32 pvLevel;
    s32 pjLevel;

    *(s32 *) REG_GXSTAT |= 0x8000;
    do {

    } while (G3X_GetMtxStackLevelPV(&pvLevel) != 0);
    do {

    } while (G3X_GetMtxStackLevelPJ(&pjLevel) != 0);
    *(s32 *) REG_MTX_MODE     = 3;
    *(s32 *) REG_MTX_IDENTITY = 0;
    *(s32 *) REG_MTX_MODE     = 0;
    if (pjLevel != 0) {
        *(s32 *) REG_MTX_POP = pjLevel;
    }
    *(s32 *) REG_MTX_IDENTITY = 0;
    *(s32 *) REG_MTX_MODE     = 2;
    *(s32 *) REG_MTX_POP      = pvLevel;
    *(s32 *) REG_MTX_IDENTITY = 0;
}
