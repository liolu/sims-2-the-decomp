/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

void Render3D_Ctor(void *);
void Render3D_Dtor(void);
void __register_global_object(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: constructs the global 3D renderer object and registers its destructor. */
__declspec(INIT) void __sinit_02117498(void) {
    Render3D_Ctor(data_0213f99c);
    __register_global_object(data_0213f99c, Render3D_Dtor, data_0213f990);
}
