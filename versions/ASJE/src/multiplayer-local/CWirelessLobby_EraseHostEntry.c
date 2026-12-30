/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern s32 memmove(s32, s32, s32);

/* Removes host entry entry from the list of found games self (0xC4 bytes per host, count at +4) by shifting the
 * following ones; returns the same address. */
s32 CWirelessLobby_EraseHostEntry(void *self, s32 entry) {
    s32 listEnd;
    listEnd = *(s32 *) self + *((s32 *) self + 1) * 196;
    memmove(entry, entry + 0xC4, ((listEnd - entry) / 196 - 1) * 0xC4);
    *((s32 *) self + 1) = *((s32 *) self + 1) - 1;
    return entry;
}
