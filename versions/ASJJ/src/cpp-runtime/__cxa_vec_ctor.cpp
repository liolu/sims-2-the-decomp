/* compiler: 1.2/sp2p3 -Cpp_exceptions on */
#include "m2c.h"

extern "C" void DestroyArrayRange(char *begin, char *end, u32 size, void (*dtor)(void *));

/* Constructs a C++ array of count elements of size bytes with arg3; on exception, destroys with arg4 the ones
 * already built. */
extern "C" void __cxa_vec_ctor(void *array, u32 count, u32 size, void (*ctor)(void *), void (*dtor)(void *)) {
    char *p = (char *) array;

    if (ctor != 0) {
        if (dtor != 0) {
            char *cur;

            try {
                for (cur = p; count > 0; count--) {
                    ctor(cur);
                    cur += size;
                }
            } catch (...) {
                DestroyArrayRange(p, cur, size, dtor);
                throw;
            }
        } else {
            for (; count > 0; count--) {
                ctor(p);
                p += size;
            }
        }
    }
}
