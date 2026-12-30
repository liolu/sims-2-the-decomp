/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 *gState;
void Mem_Copy(void *a, void *b, s32 c);

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[8];
} T16;
typedef struct {
    u8 a, b, c;
    T16 t;
} L;
typedef struct {
    u8 a, b, c;
    T16 t;
} H;

/* Sends or receives a chunk of up to 16 bytes of a trade (self: +4 direction, +0xC position, +0x10 end) in the
 * wireless packet; returns 0 once everything is sent. */
s32 CTradingGame_TransferChunk(u8 *self) {
    L packet;
    s32 chunkSize;
    u8 *recvArea;
    u8 *session;
    s32 cursor;
    s32 endPos;
    H *header;

    switch (((CTradingGame *) self)->menuId) {
        case 0:
            cursor = ((CTradingGame *) self)->unk_C;
            endPos = ((CTradingGame *) self)->unk_10;
            if ((u32) (cursor + 0x10) <= (u32) endPos) {
                chunkSize = 0x10;
            } else {
                chunkSize = endPos - cursor;
                if (chunkSize <= 0) {
                    return 0;
                }
            }
            Mem_Copy(*(u8 **) (gState + 0x4000 + 0x79C) + 0x453, (void *) cursor, chunkSize);
            session                        = *(u8 **) (gState + 0x4000 + 0x79C);
            session[0x451]                 = session[0x451] + 1;
            session                        = *(u8 **) (gState + 0x4000 + 0x79C);
            session[0x452]                 = chunkSize;
            ((CTradingGame *) self)->unk_C = ((CTradingGame *) self)->unk_C + chunkSize;
            break;
        case 1:
            session  = *(u8 **) (gState + 0x4000 + 0x79C);
            recvArea = session + 0x220;
            packet.a = recvArea[0x30];
            header   = (H *) (recvArea + 0x30);
            packet.b = header->b;
            packet.c = header->c;
            packet.t = header->t;
            if (packet.c != 0) {
                Mem_Copy((u8 *) ((CTradingGame *) self)->unk_C, &packet.t, packet.c);
            }
            ((CTradingGame *) self)->unk_C  = ((CTradingGame *) self)->unk_C + packet.c;
            ((CTradingGame *) self)->unk_10 = ((CTradingGame *) self)->unk_C;
            *(s32 *) self                   = packet.b;
            break;
        default:
            return 0;
    }
    return 1;
}
