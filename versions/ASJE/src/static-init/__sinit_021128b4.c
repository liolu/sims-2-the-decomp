/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gCamera[];
extern u8 data_02139e68[];
void Camera_Ctor(void *);
void Camera_Dtor(void);
void __register_global_object(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021128b4(void) {
    Camera_Ctor(gCamera);
    __register_global_object(gCamera, Camera_Dtor, data_02139e68);
}
