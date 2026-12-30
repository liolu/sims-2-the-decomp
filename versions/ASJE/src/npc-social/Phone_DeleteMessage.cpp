/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u32 w[4];
} Sub;

typedef struct {
    u8 r, g, b, a;
} Col;

typedef struct {
    u32 v;
} W;

typedef struct {
    W f0;
    Sub s;
    Col c;
    u32 f18;
    u16 f1c;
    u8 flag;
    u8 f1f;
    u32 f20;
} Elem;

typedef struct {
    u8 pad[8];
    Elem e[10];
} List;

/* Deletes message number idx from phone phone and moves up the following ones so that the list has no gap. */
extern "C" void Phone_DeleteMessage(List *phone, u8 idx) {
    u8 next;
    Elem tmp;

    phone->e[idx].flag = 0;
    if (idx >= 9) {
        return;
    }
    next = idx + 1;
    if (phone->e[next].flag != 1) {
        return;
    }
    do {
        tmp            = phone->e[next];
        phone->e[next] = phone->e[idx];
        phone->e[idx]  = tmp;
        idx++;
        next++;
    } while (phone->e[next].flag == 1);
}
