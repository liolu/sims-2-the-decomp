/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 Mem_New(s32 a, s32 b, s32 c);
s32 CActorSprite_CtorAlloc(s32 a, s32 b);
void CActorSprite_SetResource(s32 a, s32 b);

/* Creates a sprite at index index of group group from the description resource. */
void SpriteGroup_CreateAt(u8 *group, s32 resource, s32 index) {
    s32 r;

    r = Mem_New(0x74, 0, 4);
    if (r != 0) {
        r = CActorSprite_CtorAlloc(r, ((SpriteGroup *) group)->count);
    }
    ((s32 *) *(u8 **) group)[index] = r;
    CActorSprite_SetResource(((s32 *) *(u8 **) group)[index], resource);
    ((SpriteGroup *) group)->count = ((SpriteGroup *) group)->count + 1;
}
