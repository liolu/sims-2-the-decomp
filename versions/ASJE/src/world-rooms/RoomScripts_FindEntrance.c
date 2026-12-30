/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u32 *tbl;
    u8 pad[0xE];
    u16 n;
} Hdr;

/* Returns the room entrance with id entranceId (s16 position, angles, id at +0xC), or else the one with id 0. */
u32 *RoomScripts_FindEntrance(Hdr *header, s32 entranceId) {
    u32 foundIndex;
    u32 i;
    u32 *table;

    foundIndex = header->n;
    i          = 0;
    if (i < foundIndex) {
        table = header->tbl;
        do {
            if (entranceId == *(u8 *) (table[i] + 12)) {
                return table + i;
            }
            if (*(u8 *) (((volatile u32 *) table)[i] + 12) == 0) {
                foundIndex = i;
            }
            i += 1;
        } while (i < ((volatile Hdr *) header)->n);
    }
    return header->tbl + foundIndex;
}
