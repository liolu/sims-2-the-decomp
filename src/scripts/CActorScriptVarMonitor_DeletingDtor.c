/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CActor_BaseDtor();
M2C_UNK Mem_Delete(M2C_UNK **);
extern M2C_UNK CActorScriptVarMonitor_vtable;

/* Destructor of CActorScriptVarMonitor that also frees its memory (0x20 bytes). */
M2C_UNK **CActorScriptVarMonitor_DeletingDtor(M2C_UNK **self) {
    *self = &CActorScriptVarMonitor_vtable;
    CActor_BaseDtor();
    Mem_Delete(self);
    return self;
}
