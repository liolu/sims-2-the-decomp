#include "m2c.h"
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    u16 d;
    u16 e;
} T14;

/* Initialises an empty model resource: no file, no texture, file id 0xFFFF. */
void ModelRes_Ctor(T14 *res) {
    res->a = 0;
    res->b = 0;
    res->c = 0;
    res->d = 0xFFFF;
    res->e = 0;
}
