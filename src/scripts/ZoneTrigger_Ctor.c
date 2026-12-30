/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK Zone_BaseCtor();

/* Constructor of a type 0x13 zone, a script trigger: half size 1.0, mode 2 (repeats), group and script 0. */
void *ZoneTrigger_Ctor(ZoneTrigger *arg0) {
    volatile s32 tmp[6];
    s32 v;
    s32 w;
    Zone_BaseCtor();
    arg0->mode     = 2;
    arg0->groupId  = 0;
    arg0->scriptId = 0;
    arg0->hasRun   = 0;
    tmp[2]         = 0x1000;
    tmp[3]         = 0x1000;
    tmp[4]         = 0x1000;
    arg0->unk_C    = 0x1000;
    v              = tmp[3];
    tmp[0]         = v;
    arg0->unk_10   = v;
    w              = tmp[4];
    tmp[1]         = w;
    arg0->unk_14   = w;
    arg0->unk_18   = 0x13;
    return arg0;
}
