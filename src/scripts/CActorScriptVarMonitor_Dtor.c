/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CActor_BaseDtor();
extern M2C_UNK CActorScriptVarMonitor_vtable;

/* Complete destructor of CActorScriptVarMonitor, the invisible actor that waits for a condition before running a
 * script. */
M2C_UNK **CActorScriptVarMonitor_Dtor(M2C_UNK **self) {
    *self = &CActorScriptVarMonitor_vtable;
    CActor_BaseDtor();
    return self;
}
