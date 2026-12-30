/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern u32 data_02142ec8;
extern u32 data_02142ecc;
void BinkSound_Open(void);

/* Gives Bink the DS sound output: the low 16 bits of resources are the allowed channels (0x30 in the game), the
 * next bits the alarms. Returns the open function. */
void *BinkSound_OpenSystem(u32 resources) {
    u32 channelMask = (u16) resources;
    u32 alarmMask   = (u8) (resources >> 16);

    if (channelMask == 0 || alarmMask == 0) {
        return 0;
    }
    data_02142ec8 = channelMask;
    data_02142ecc = alarmMask;
    return (void *) BinkSound_Open;
}
