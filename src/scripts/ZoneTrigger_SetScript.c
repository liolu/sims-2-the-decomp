#include "m2c.h"

typedef struct Func0209b7bcObj {
    u8 unk_00[0x1C];
    s8 unk_1C;
    s8 unk_1D;
    s8 unk_1E;
} Func0209b7bcObj;

/* Configures a trigger: arg1 mode (+0x1C, 0 = only once), groupId actor group (+0x1D), scriptId script to run
 * (+0x1E). */
void ZoneTrigger_SetScript(void *zone, s8 arg1, s8 groupId, s8 scriptId) {
    Func0209b7bcObj *obj = zone;

    obj->unk_1C = arg1;
    obj->unk_1D = groupId;
    obj->unk_1E = scriptId;
}
