#include "m2c.h"
extern u8 CActorScriptVarMonitor_Dtor[];
extern u8 CActorScriptVarMonitor_Update[];
extern u8 CActorScriptVarMonitor_DeletingDtor[];
extern u8 CActor_Draw[];
u32 CActorScriptVarMonitor_vtable[4] = {(u32) &CActorScriptVarMonitor_Dtor, (u32) &CActorScriptVarMonitor_DeletingDtor,
                                        (u32) &CActorScriptVarMonitor_Update, (u32) &CActor_Draw};
