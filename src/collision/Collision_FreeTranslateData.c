/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK __cxa_vec_delete(s32, M2C_UNK, M2C_UNK, M2C_UNK *);
extern M2C_UNK Collision_TranslateGroupDtor;

/* Frees the collision shape groups of translateData and resets their count to zero. */
void *Collision_FreeTranslateData(void *translateData) {
    s32 groups;

    groups = M2C_FIELD(translateData, s32 *, 0);
    if (groups != 0) {
        __cxa_vec_delete(groups, 8, 8, &Collision_TranslateGroupDtor);
    }
    M2C_FIELD(translateData, s32 *, 0)  = 0;
    M2C_FIELD(translateData, s8 *, 0xA) = 0;
    return translateData;
}
