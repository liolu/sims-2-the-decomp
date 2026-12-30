/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02103e40Cmd {
    u8 unk_00[0xC];
    s32 unk_0C;
    s32 unk_10;
    u32 unk_14;
} Func02103e40Cmd;

typedef struct Func02103e40Obj {
    Func02103e40Cmd *unk_00;
    u8 unk_04[0x14];
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    u8 unk_24[0xBC];
    u8 unk_E0[0x100];
} Func02103e40Obj;

void DC_InvalidateRange(u8 *, s32);
void MI_CpuCopy8(u8 *, s32, s32);
void CARDi_EndBackupTask(Func02103e40Obj *);
s32 CARDi_Request(Func02103e40Obj *, s32, s32);

/* Backup memory read task: reads by pages of 0x100 bytes (command 6) into a buffer, then copies to the destination
 * until the end. */
void CARDi_ReadBackup(Func02103e40Obj *arg0) {
    u32 len;
    u8 *buf;

    buf = arg0->unk_E0;
loop_1:
    len = (u32) arg0->unk_20;
    if (len > 0x100U) {
        len = 0x100;
    }
    DC_InvalidateRange(buf, 0x100);
    arg0->unk_00->unk_0C = arg0->unk_18;
    arg0->unk_00->unk_10 = (s32) buf;
    arg0->unk_00->unk_14 = len;
    if (CARDi_Request(arg0, 6, 1) != 0) {
        MI_CpuCopy8(buf, arg0->unk_1C, (s32) len);
        arg0->unk_18 = (s32) (arg0->unk_18 + len);
        arg0->unk_1C = (s32) (arg0->unk_1C + len);
        /* The casts keep this a plain assignment: as `-=` the compiler keeps &unk_20 in a register. */
        arg0->unk_20 = (s32) ((u32) arg0->unk_20 - len);
        if (arg0->unk_20 != 0) {
            goto loop_1;
        }
    }
    CARDi_EndBackupTask(arg0);
}
