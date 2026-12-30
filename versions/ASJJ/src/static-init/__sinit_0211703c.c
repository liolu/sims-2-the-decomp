/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 gHostList[3];
extern u8 data_0213fce0[];
void __register_global_object(void *, void *, void *);
void HostList_Dtor(void);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_0211703c(void) {
    gHostList[0] = 0;
    gHostList[1] = 0;
    gHostList[2] = 0;
    __register_global_object(gHostList, HostList_Dtor, data_0213fce0);
}
