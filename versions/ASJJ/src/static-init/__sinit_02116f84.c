/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

void Render3D_Ctor(void *);
void Render3D_Dtor(void);
void __register_global_object(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: sets the global math constants: identity matrix, zero and one vectors, pi and common angles. */
__declspec(INIT) void __sinit_02116f84(void) {
    Render3D_Ctor(data_0213f4c4);
    __register_global_object(data_0213f4c4, Render3D_Dtor, data_0213f4b8);
}
