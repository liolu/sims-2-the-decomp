/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef enum {
    ONE = 1
} EO;
typedef enum {
    ZERO = 0
} EZ;

extern s32 gScreen;
extern u8 gActorLists;
void *CListManager_GetHead(s32);
s32 Random_GetRange(s32, s32);

/* Picks a random actor of the room other than exclude, of type wantType and id wantId (-1 = any); returns 0 if
 * none. */
void *World_PickRandomActor(s32 dummy, void *exclude, s32 wantType, s32 wantId) {
    u8 countdown;
    s32 ok;
    s32 ip;
    u16 t;
    void *node;
    s32 f;
    u16 type;
    u16 actorId;
    s32 start;
    EZ zero;
    EO one;
    void *cur;
    countdown = (u8) Random_GetRange(0, 0x14);
    start     = countdown;
    if (exclude == NULL) {
        return NULL;
    }
    if (CListManager_GetHead((s32) ((u8 *) &gActorLists + gScreen * 0x34)) != NULL) {
        one  = ONE;
        zero = ZERO;
        do {
            cur = CListManager_GetHead(gScreen * 0x34 + (s32) &gActorLists);
            if (cur != NULL) {
                do {
                    node    = M2C_FIELD(cur, void **, 0);
                    type    = M2C_FIELD(node, u16 *, 0xC);
                    actorId = M2C_FIELD(node, u16 *, 0xA);
                    ok      = one;
                    if (type != 2 && type != 13) {
                        ip = zero;
                        if (type == 11) {
                            f = one;
                            t = actorId + 0xFF06;
                            if (t <= 5) {
                                if ((one << t) & 0x23) {
                                    f = zero;
                                }
                            }
                            if (f != 0) {
                                ip = one;
                            }
                        }
                        if (ip == 0) {
                            ok = zero;
                        }
                    }
                    if ((ok != 0 || type == 1) &&
                        (type != M2C_FIELD(exclude, u16 *, 0xC) || actorId != M2C_FIELD(exclude, u16 *, 0xA)) &&
                        (wantType == -1 || wantType == type) && (wantId == -1 || wantId == actorId)) {
                        if (countdown != 0) {
                            countdown -= 1;
                        }
                        if (countdown == 0) {
                            return node;
                        }
                    }
                    cur = M2C_FIELD(cur, void **, 4);
                } while (cur != NULL);
            }
        } while (countdown != start);
    }
    return NULL;
}
