/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

extern u8 CVBlankMembraneMask_vtable;
extern u8 IHBlankEffect_vtable;
extern s32 gHBlankEffect;
void HBlank_ClearHandler(void *);
void IVBlankProcess_BaseDtor(void *);
void Mem_Delete(void *);

/* Deleting destructor of the membrane mask: removes the line effect, disables both windows of the sub screen and
 * frees the memory. */
void *CVBlankMembraneMask_DeletingDtor(void *self) {
    *(u8 **) self = &CVBlankMembraneMask_vtable;
    HBlank_ClearHandler(self);
    gHBlankEffect = 0;
    *(s32 *) REG_DISPCNT_SUB &= ~0x6000;
    *(u8 **) self = &IHBlankEffect_vtable;
    IVBlankProcess_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
