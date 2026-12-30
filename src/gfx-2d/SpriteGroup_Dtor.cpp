/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct VA {
    virtual ~VA();
    virtual void f1();
};

extern "C" void Mem_Delete(void *arg0);

/* Destroys all the sprites of group group, then frees its array. */
extern "C" u8 *SpriteGroup_Dtor(u8 *group) {
    u32 i;
    VA *sprite;

    for (i = 0; i < ((SpriteGroup *) group)->capacity; i++) {
        sprite = ((VA **) (*(u8 ***) group))[i];
        if (sprite != 0) {
            delete sprite;
            ((VA **) (*(u8 ***) group))[i] = 0;
        }
    }
    Mem_Delete(*(void **) group);
    *(void **) group = 0;
    return group;
}
