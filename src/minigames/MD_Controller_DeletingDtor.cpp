/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" {
void MetalDetector_StopDisplay(void *);
void Mem_Delete(void *);
extern u8 CMenu_vtable;
extern u8 MD_Controller_vtable;
}

/* Deleting destructor of the detector: stops the ground perspective, destroys the target and the 4 icon pairs,
 * then frees the memory. */
extern "C" void *MD_Controller_DeletingDtor(void *self) {
    s32 i;
    VA **slots = (VA **) self;

    *(u8 **) self = &MD_Controller_vtable;
    MetalDetector_StopDisplay((u8 *) self + 0x3C);
    if (slots[0x64 / 4] != NULL) {
        if (slots[0x64 / 4] != NULL) {
            slots[0x64 / 4]->f1();
        }
    }
    i = 0;
    do {
        if (slots[i + 0x68 / 4] != NULL) {
            slots[i + 0x68 / 4]->f1();
        }
        if (slots[i + 0x78 / 4] != NULL) {
            slots[i + 0x78 / 4]->f1();
        }
        i += 1;
    } while (i < 4);
    *(u8 **) self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
