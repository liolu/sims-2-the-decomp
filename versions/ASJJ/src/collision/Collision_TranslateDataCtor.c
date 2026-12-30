#include "m2c.h"
typedef struct {
    s32 a;
    s32 b;
    u8 c;
    u8 d;
    u8 e;
    u8 f;
    u16 g;
    u16 h;
} T20;

/* Constructor of an actor's collision data: everything zero, file 0xFFFF. */
void Collision_TranslateDataCtor(T20 *data) {
    data->a = 0;
    data->b = 0;
    data->c = 0;
    data->d = 0;
    data->e = 0;
    data->f = 0;
    data->g = 0;
    data->h = 0xFFFF;
}
