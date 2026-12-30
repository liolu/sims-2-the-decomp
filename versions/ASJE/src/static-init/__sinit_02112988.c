/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gRoomLights[];
extern u8 data_0213d5fc[];
void CListManager_CtorStatic(void *);
void Light_ListDtor(void);
void __register_global_object(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112988(void) {
    CListManager_CtorStatic(gRoomLights);
    __register_global_object(gRoomLights, Light_ListDtor, data_0213d5fc);
}
