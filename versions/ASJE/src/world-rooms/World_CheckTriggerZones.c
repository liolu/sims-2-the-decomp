/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 World_GetTriggerZones(s32, s32);
s32 CListManager_GetHead(s32);
void State_TryEnterExit(s32, s32);
void ZoneTrigger_Run(s32);
extern u8 gState;

/* Tests whether actor actor is inside a box of the list at World+0x34: type 0x12 = exit to another room, 0x13 =
 * zone that runs a script. */
s32 World_CheckTriggerZones(u8 *world, u8 *actor) {
    volatile s32 sp[13];
    s32 isHero;
    u8 *node;
    u8 *actorPos;
    s32 *n;
    volatile s32 *nv;
    s32 diffX;
    s32 r0;
    s32 r2;
    s32 r3;
    s32 lr;
    s32 list;

    isHero = (*(u16 *) (actor + 0xC) == 1);
    list   = World_GetTriggerZones((s32) world, *(u16 *) (actor + 0xC));
    node   = (u8 *) CListManager_GetHead(list);
    if (node != NULL) {
        actorPos = actor + 0x78;
        while (node != NULL) {
            n      = *(s32 **) node;
            nv     = n;
            sp[9]  = n[2];
            r0     = *(s32 *) (actorPos + 8);
            r3     = n[1];
            r2     = r0 - n[2];
            sp[10] = r3;
            r0     = *(s32 *) (actorPos + 4);
            lr     = n[0];
            r0     = r0 - r3;
            sp[11] = lr;
            diffX  = *(s32 *) actorPos;
            r3     = nv[3];
            diffX  = diffX - lr;
            r3     = -r3;
            sp[0]  = r3;
            sp[3]  = r3;
            if (!(diffX < r3)) {
                r3    = nv[3];
                sp[4] = r3;
                if (!(diffX > r3)) {
                    r3    = -nv[4];
                    sp[1] = r3;
                    sp[5] = r3;
                    if (!(r0 < r3)) {
                        r3    = nv[4];
                        sp[6] = r3;
                        if (!(r0 > r3)) {
                            r0    = -nv[5];
                            sp[2] = r0;
                            sp[7] = r0;
                            if (!(r2 < r0)) {
                                r0    = nv[5];
                                sp[8] = r0;
                                if (!(r2 > r0)) {
                                    r0 = *((volatile u8 *) nv + 0x18);
                                    if (r0 == 0x12) {
                                        State_TryEnterExit(*(s32 *) &gState, (s32) n);
                                    } else if (r0 == 0x13) {
                                        if (isHero != 0) {
                                            ZoneTrigger_Run((s32) n);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            node = *(u8 **) (node + 4);
        }
    }
    return 0;
}
