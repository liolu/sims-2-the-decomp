/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad[6];
    u16 count;
} Entry;
typedef struct {
    u8 pad[0x24];
    u8 sub[4];
    Entry *entries;
} B;
typedef struct {
    u32 pad;
    B *b;
} A;
typedef struct {
    u8 idx;
    u8 mode;
    u8 flag;
} Cmd;
typedef struct {
    u32 pad;
    u32 flags;
    u8 x;
    u8 y;
} Obj;
typedef struct {
    u8 pad[0xf8];
    Obj *obj;
} G;

Obj *ScriptGroup_GetActor(Entry *, u16);
void ScriptSet_RemoveActor(void *, u8, u8);
extern G *gWorld;

/* Script command 0x02: for each actor of group p0, p1 = 0 removes it, 1 sets or clears flag mask 1, 2 sets or
 * clears flag mask 4, according to p2. */
void Script_OpSetGroupState(A *context, Cmd *params) {
    u16 count;
    u16 i;
    u8 groupIndex;
    Obj *actor;
    groupIndex = params->idx;
    count      = context->b->entries[groupIndex].count;
    for (i = 0; i < count; i++) {
        if (groupIndex == 0xff) {
            actor = gWorld->obj;
        } else {
            actor = ScriptGroup_GetActor(&context->b->entries[groupIndex], i);
        }
        if (actor != NULL) {
            u8 mode = params->mode;
            u8 flag = params->flag;
            switch (mode) {
                case 0:
                    ScriptSet_RemoveActor(context->b->sub, actor->x, actor->y);
                    break;
                case 1:
                    if (flag == 1) {
                        actor->flags |= 1;
                    } else {
                        actor->flags &= ~1;
                    }
                    break;
                case 2:
                    if (flag == 1) {
                        actor->flags |= 4;
                    } else {
                        actor->flags &= ~4;
                    }
                    break;
            }
        }
    }
}
