#include "m2c.h"

extern M2C_UNK data_02147980;

/* Sound library: stores the handler handler and argument handlerArg of alarm alarmNo and returns its new id. */
u8 SNDi_SetAlarmHandler(s32 alarmNo, s32 handler, s32 handlerArg) {
    s32 offset;
    void *alarm;

    offset                                          = alarmNo * 0xC;
    *((M2C_UNK *) ((s8 *) &data_02147980 + offset)) = handler;
    alarm                                           = (M2C_UNK *) ((s8 *) &data_02147980 + offset);
    M2C_FIELD(alarm, volatile s32 *, 4)             = handlerArg;
    M2C_FIELD(alarm, volatile u8 *, 8)              = (u8) (M2C_FIELD(alarm, volatile u8 *, 8) + 1);
    return M2C_FIELD(alarm, volatile u8 *, 8);
}
