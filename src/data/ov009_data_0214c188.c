#include "m2c.h"
extern u8 IActorStylus_Update[];
extern u8 CButtonRetrieve_DeletingDtor[];
extern u8 CButtonRetrieve_Dtor[];
u32 CButtonRetrieve_vtable[3] = {(u32) &CButtonRetrieve_Dtor, (u32) &CButtonRetrieve_DeletingDtor, (u32) &IActorStylus_Update};
