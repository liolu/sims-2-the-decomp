/* compiler: 1.2/sp2p3  */
#include "game.h"
/* func_0203fdec from sims-2-the/src/auto/func_0203fdec.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
struct VA {
    virtual void f0();
    virtual void f1();
};
extern "C" {
extern s32 CActorObject_CtorFromId(s32, u8);
extern s32 Mem_New(s32, s32, s32);
extern s32 ScriptGroup_GetActor(s32, s32);
extern GameWorld *gWorld;

/* Script command 0x4E: deletes the object held in slot p4 of actor (p0,p1) and, if p2 = 0, creates object p3
 * there. */
void Script_OpSetActorAttachment(void *context, void *params) {
    u8 *paramBytes = (u8 *) params;
    u8 *actor;
    VA *interact;
    u8 *heldObject;
    u8 groupIndex = paramBytes[0];
    u8 actorIndex = paramBytes[1];

    if (groupIndex == 0xFF) {
        actor = (u8 *) gWorld->player;
    } else {
        actor = (u8 *) ScriptGroup_GetActor(*(s32 *) (*(u8 **) ((u8 *) context + 4) + 0x28) + groupIndex * 8, actorIndex);
    }
    if (actor == 0) {
        return;
    }
    heldObject = *(u8 **) (actor + paramBytes[4] * 4 + 0x1C);
    if (heldObject != 0) {
        ((CActor *) heldObject)->flags |= 0x82;
        interact = *(VA **) (*(u8 **) (actor + paramBytes[4] * 4 + 0x1C) + 0x130);
        if (interact != 0) {
            if (interact != 0) {
                interact->f1();
            }
            *(s32 *) (*(u8 **) (actor + paramBytes[4] * 4 + 0x1C) + 0x130) = 0;
        }
        *(s32 *) (actor + paramBytes[4] * 4 + 0x1C) = 0;
    }
    if (paramBytes[2] != 0) {
        return;
    }
    {
        s32 r = Mem_New(0x214, 3, 4);
        if (r != 0) {
            r = CActorObject_CtorFromId(r, paramBytes[3]);
        }
        *(s32 *) (actor + paramBytes[4] * 4 + 0x1C) = r;
    }
}
}
