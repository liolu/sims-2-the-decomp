/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gVideoScreenMenuObject[];
extern u8 data_0213aeac[];
void Video_Ctor(void *);
void Video_Dtor(void);
void __register_global_object(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: constructs the global video screen menu gVideoScreenMenuObject and registers its destructor. */
__declspec(INIT) void __sinit_02112a84(void) {
    Video_Ctor(gVideoScreenMenuObject);
    __register_global_object(gVideoScreenMenuObject, Video_Dtor, data_0213aeac);
}
