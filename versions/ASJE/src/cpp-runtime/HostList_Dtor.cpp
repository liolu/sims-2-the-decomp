/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Alloc {};

struct Vec {
    s32 data;
    s32 size;
};

extern "C" void Mem_Delete(s32);

static inline void destroy(Alloc a) {}

/* Destroys the wireless host list and frees its array. */
extern "C" Vec *HostList_Dtor(Vec *v) {
    s32 n = v->size;
    destroy(Alloc());
    v->size -= n;
    if (v->data != 0) {
        Mem_Delete(v->data);
    }
    return v;
}
