#include "m2c.h"
extern u8 CScene_Dtor[];
extern u8 CScene_DeletingDtor[];
u32 CScene_vtable[2] = {(u32) &CScene_Dtor, (u32) &CScene_DeletingDtor};
