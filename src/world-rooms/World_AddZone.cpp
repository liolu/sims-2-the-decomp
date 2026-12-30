/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2(void *b);
};

extern "C" void *Mem_New(s32, s32, s32);
extern "C" void *Zone_CtorGeneric(void *);
extern "C" void *Zone_CtorDust(void *);
extern "C" void *ZoneTrigger_Ctor(void *);
extern "C" void *ZoneExit_Ctor(void *);
extern "C" void *Zone_CtorWander(void *);

/* Creates a zone of type type (center center, half halfSize halfSize) and adds it to the world: types 0x12 and
 * 0x13 go to the list at +0x34, others at +0. Returns the zone, or 0 for type 21. */
extern "C" void *World_AddZone(GameWorld *world, void *center, void *halfSize, s32 type) {
    volatile s32 sp[6];
    void *var_r4;
    s32 v;

    var_r4 = NULL;
    switch (type) {
        case 0:
            var_r4 = Mem_New(0x1C, 3, 4);
            if (var_r4 != NULL) {
                var_r4 = Zone_CtorWander(var_r4);
            }
            break;
        case 1:
            var_r4 = Mem_New(0x1C, 3, 4);
            if (var_r4 != NULL) {
                var_r4 = Zone_CtorDust(var_r4);
            }
            break;
        case 18:
            var_r4 = Mem_New(0x20, 3, 4);
            if (var_r4 != NULL) {
                var_r4 = ZoneExit_Ctor(var_r4);
            }
            break;
        case 19:
            var_r4 = Mem_New(0x20, 3, 4);
            if (var_r4 != NULL) {
                var_r4 = ZoneTrigger_Ctor(var_r4);
            }
            break;
        case 21:
            break;
        default:
            var_r4 = Mem_New(0x1C, 3, 4);
            if (var_r4 != NULL) {
                var_r4 = Zone_CtorGeneric(var_r4);
            }
            break;
    }
    if (var_r4 != NULL) {
        *(s8 *) ((u8 *) var_r4 + 0x18)  = (s8) type;
        v                               = *(s32 *) center;
        sp[0]                           = v;
        *(s32 *) var_r4                 = v;
        v                               = *(s32 *) ((u8 *) center + 4);
        sp[1]                           = v;
        *(s32 *) ((u8 *) var_r4 + 4)    = v;
        v                               = *(s32 *) ((u8 *) center + 8);
        sp[2]                           = v;
        *(s32 *) ((u8 *) var_r4 + 8)    = v;
        v                               = *(s32 *) halfSize;
        sp[3]                           = v;
        *(s32 *) ((u8 *) var_r4 + 0xC)  = v;
        v                               = *(s32 *) ((u8 *) halfSize + 4);
        sp[4]                           = v;
        *(s32 *) ((u8 *) var_r4 + 0x10) = v;
        v                               = *(s32 *) ((u8 *) halfSize + 8);
        sp[5]                           = v;
        *(s32 *) ((u8 *) var_r4 + 0x14) = v;
        if ((u32) (type - 0x12) <= 1U) {
            ((VA *) world->triggerZones)->f2(var_r4);
        } else {
            ((VA *) ((void *) world))->f2(var_r4);
        }
    }
    return var_r4;
}
