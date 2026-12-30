#include "m2c.h"

typedef struct Func02015EE8Pair {
    s32 unk_00;
    s32 unk_04;
} Func02015EE8Pair;

/* Copies the hardware attributes of an OAM sprite from arg1 to dest. */
void Oam_CopyAttributes(Func02015EE8Pair *dest, Func02015EE8Pair *arg1) {
    dest->unk_00 = arg1->unk_00;
    dest->unk_04 = arg1->unk_04;
}
