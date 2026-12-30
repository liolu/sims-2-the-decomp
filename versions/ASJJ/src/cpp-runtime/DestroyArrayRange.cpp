/* compiler: 1.2/sp2p3 -Cpp_exceptions on */
#include "m2c.h"

namespace std {
    void terminate();
}

/* Destroys backwards the C++ elements between begin and end; any exception thrown during this terminates the
 * program. */
extern "C" void DestroyArrayRange(char *begin, char *end, u32 size, void (*dtor)(void *)) {
    try {
        while (end > begin) {
            end -= size;
            dtor(end);
        }
    } catch (...) {
        std::terminate();
    }
}
