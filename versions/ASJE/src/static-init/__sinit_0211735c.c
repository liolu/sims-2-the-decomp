/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

void Render3D_Ctor(void *);
void Render3D_Dtor(void);
void __register_global_object(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_0211735c(void) {
    Render3D_Ctor(data_0213f85c);
    __register_global_object(data_0213f85c, Render3D_Dtor, data_0213f850);
}
