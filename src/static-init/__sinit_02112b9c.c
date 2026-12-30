/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK CListManager_CtorStatic(M2C_UNK *);
M2C_UNK __register_global_object(M2C_UNK *, M2C_UNK *, M2C_UNK *);
extern M2C_UNK data_0213e3c8;
extern M2C_UNK gVBlankProcesses;
extern M2C_UNK IVBlankProcess_ListDtor;

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: initialises the global list gVBlankProcesses and registers its destructor. */
__declspec(INIT) void __sinit_02112b9c(void) {
    CListManager_CtorStatic(&gVBlankProcesses);
    __register_global_object(&gVBlankProcesses, &IVBlankProcess_ListDtor, &data_0213e3c8);
}
