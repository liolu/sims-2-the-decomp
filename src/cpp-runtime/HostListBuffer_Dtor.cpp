/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Alloc {};

struct Vec {
    s32 data;
    s32 size;
};

extern "C" void Mem_Delete(s32);

static inline void destroy(Alloc a) {}

/* Frees the temporary array used while the host list grows. */
extern "C" Vec *HostListBuffer_Dtor(Vec *v) {
    s32 n;
    v->size = 0;
    n       = v->size;
    destroy(Alloc());
    v->size -= n;
    if (v->data != 0) {
        Mem_Delete(v->data);
    }
    return v;
}
