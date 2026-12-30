/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CActor_Draw[];
extern u8 CActorScriptVarMonitor_Dtor[];
extern u8 CActorScriptVarMonitor_DeletingDtor[];
extern u8 CActorScriptVarMonitor_Update[];

u32 CActorScriptVarMonitor_vtable[4] = {(u32) &CActorScriptVarMonitor_Dtor, (u32) &CActorScriptVarMonitor_DeletingDtor,
                                        (u32) &CActorScriptVarMonitor_Update, (u32) &CActor_Draw};
