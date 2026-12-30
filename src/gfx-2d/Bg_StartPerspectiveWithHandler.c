/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK GX_HBlankIntr(M2C_UNK);
M2C_UNK OS_EnableIrqMask(M2C_UNK);
M2C_UNK OS_SetIrqFunction(M2C_UNK, M2C_UNK);
M2C_UNK OS_EnableInterrupts(M2C_UNK, u16);

typedef struct Func02048368Obj {
    u8 unk_00[0x28];
    s32 unk_28;
    s32 unk_2C;
    s8 unk_30;
} Func02048368Obj;

/* Starts the background perspective effect (generic) with the HBlank routine handler supplied by the caller. */
void Bg_StartPerspectiveWithHandler(void *view, M2C_UNK handler) {
    Func02048368Obj *obj = view;
    u16 ime;

    obj->unk_30         = 1;
    gBgPerspectiveLines = obj->unk_28;
    data_027e1100       = obj->unk_2C;
    GX_HBlankIntr(1);
    OS_SetIrqFunction(2, handler);
    OS_EnableIrqMask(2);
    ime              = *(u16 *) REG_IME;
    *(u16 *) REG_IME = 1;
    OS_EnableInterrupts(1, ime);
    *(u16 *) REG_DISPSTAT |= 0x10;
}
