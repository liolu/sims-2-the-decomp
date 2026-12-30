/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CActorScriptVarMonitor_SetTimer(s32, u16);
s32 CActorScriptVarMonitor_Ctor(s32, u8, u8, M2C_UNK);
s32 Mem_New(M2C_UNK, M2C_UNK, M2C_UNK);

/* Script command 0x09: creates a type 2 (timer) CActorScriptVarMonitor with the u16 value p0 and parameters p2,
 * p3. */
void Script_OpCreateVarMonitor(s32 context, void *params) {
    s32 monitor;

    monitor = Mem_New(0x20, 0, 4);
    if (monitor != 0) {
        monitor = CActorScriptVarMonitor_Ctor(monitor, M2C_FIELD(params, u8 *, 2), M2C_FIELD(params, u8 *, 3), 1);
    }
    if (monitor == 0) {
        return;
    }
    CActorScriptVarMonitor_SetTimer(monitor, M2C_FIELD(params, u16 *, 0));
}
