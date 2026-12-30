/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct Unk0203fef8_B {
    u8 unk0[0x28];
    u8 *table;
} Unk0203fef8_B;

typedef struct Unk0203fef8 {
    s32 unk0;
    Unk0203fef8_B *b;
} Unk0203fef8;

extern GameWorld *gWorld;
s32 ScriptGroup_GetActor(void *, s32);
void CActorMapExit_Open(s32);

/* Script command 0x4D: advances state +0x211 of actor (p0,p1) (opens it as a map exit), animation 0x87 from state
 * 0; exact role unknown. */
void Script_OpAdvanceActorState211(Unk0203fef8 *obj, u8 *params) {
    u8 groupIndex = params[0];
    u8 arg        = params[1];
    s32 actorAddr;
    if (groupIndex == 0xFF) {
        actorAddr = (s32) gWorld->player;
    } else {
        actorAddr = ScriptGroup_GetActor(obj->b->table + groupIndex * 8, arg);
    }
    if (actorAddr == 0) {
        return;
    }
    CActorMapExit_Open(actorAddr);
}
