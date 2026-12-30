/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 gHostList[3];
extern u8 data_021401b8[];
void __register_global_object(void *, void *, void *);
void HostList_Dtor(void);

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: empties the global host list gHostList and registers its destructor. */
__declspec(INIT) void __sinit_02117550(void) {
    gHostList[0] = 0;
    gHostList[1] = 0;
    gHostList[2] = 0;
    __register_global_object(gHostList, HostList_Dtor, data_021401b8);
}
