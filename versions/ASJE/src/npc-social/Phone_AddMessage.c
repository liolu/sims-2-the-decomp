/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 a, b, c, d;
} Q;
typedef struct {
    u8 x, y;
} P2;

/* Stores message message (0x24 bytes) in the first free of the 10 slots of phone phone, unread, and raises the new
 * message signal; lost if all are full. */
void Phone_AddMessage(u8 *phone, u8 *message) {
    u8 i;
    u8 *slot;
    u8 *seenBase;

    for (i = 0; i < 10; i++) {
        slot = phone + i * 0x24;
        if (slot[0x26] == 0) {
            *(s32 *) (slot + 8)      = *(s32 *) message;
            *(Q *) (slot + 0xc)      = *(Q *) (message + 4);
            seenBase                 = phone + 0x27;
            *(P2 *) (slot + 0x1c)    = *(P2 *) (message + 0x14);
            *(P2 *) (slot + 0x1e)    = *(P2 *) (message + 0x16);
            *(s32 *) (slot + 0x20)   = *(s32 *) (message + 0x18);
            *(u16 *) (slot + 0x24)   = *(u16 *) (message + 0x1c);
            slot[0x26]               = message[0x1e];
            (seenBase + i * 0x24)[0] = message[0x1f];
            *(s32 *) (slot + 0x28)   = *(s32 *) (message + 0x20);
            (seenBase + i * 0x24)[0] = 0;
            phone[0]                 = 1;
            phone[0x194]             = 0;
            return;
        }
    }
}
