/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020D9BB4Obj {
    u16 unk_00;
    s32 unk_04;
} Func020D9BB4Obj;

s32 RomBin_LoadUnpacked(u16);

/* Stores in ref the resource ID resourceId (u16 at +0) and the pointer to the loaded data at +4; used when a scene
 * is created. */
void Resource_AcquireRef(void *ref, u16 resourceId) {
    Func020D9BB4Obj *obj = ref;

    obj->unk_00 = resourceId;
    obj->unk_04 = RomBin_LoadUnpacked(obj->unk_00);
}
