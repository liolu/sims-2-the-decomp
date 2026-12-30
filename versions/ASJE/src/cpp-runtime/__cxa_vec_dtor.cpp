/* compiler: 1.2/sp2p3 -Cpp_exceptions on */
#include "m2c.h"

namespace std {
    void terminate();
}

/* Destroys a C++ array of count elements from the end; if a destructor fails, destroys the rest then rethrows the
 * exception. */
extern "C" void __cxa_vec_dtor(void *array, u32 count, u32 size, void (*dtor)(void *)) {
    if (dtor != 0) {
        char *p = (char *) array + count * size;

        try {
            for (; count > 0; count--) {
                p -= size;
                dtor(p);
            }
        } catch (...) {
            try {
                while (--count > 0) {
                    p -= size;
                    dtor(p);
                }
            } catch (...) {
                std::terminate();
            }
            throw;
        }
    }
}
