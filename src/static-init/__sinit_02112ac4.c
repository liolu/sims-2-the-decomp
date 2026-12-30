/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gRoomLights[];
extern u8 data_0213d73c[];
void CListManager_CtorStatic(void *);
void Light_ListDtor(void);
void __register_global_object(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: initialises the global list gRoomLights and registers its destructor. */
__declspec(INIT) void __sinit_02112ac4(void) {
    CListManager_CtorStatic(gRoomLights);
    __register_global_object(gRoomLights, Light_ListDtor, data_0213d73c);
}
