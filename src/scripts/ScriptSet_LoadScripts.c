/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *name;
    u8 *data;
} Ent;
typedef struct {
    u8 pad0[8];
    Ent *ents;
    u8 padc[0xE];
    u16 cnt;
} Obj;

extern s32 __cxa_vec_newinit(s32, s32, s32, s32, void *, void *);
extern void ScriptSet_ScriptCtor(void);
extern void ScriptSet_ScriptDtor(void);

/* Reads the script table of a room: for each one, the list of command numbers and the parameter block. */
void ScriptSet_LoadScripts(Obj *scriptSet, u8 *scriptHeap, u8 *fileData) {
    u16 *offsets;
    u8 *names;
    u32 i;

    if (scriptSet->cnt == 0) {
        return;
    }
    scriptSet->ents             = (Ent *) __cxa_vec_newinit(*(s32 *) (scriptHeap + 0xC), scriptSet->cnt, 8, 8,
                                                            (void *) ScriptSet_ScriptCtor, (void *) ScriptSet_ScriptDtor);
    *(s32 *) (scriptHeap + 0xC) = *(s32 *) (scriptHeap + 0xC) + (scriptSet->cnt * 8 + 8);
    offsets                     = (u16 *) (fileData + 0x10 + *(u16 *) (fileData + 8));
    i                           = 0;
    names                       = (u8 *) (offsets + scriptSet->cnt);
    if (scriptSet->cnt <= i) {
        return;
    }
    do {
        u8 *d   = (u8 *) offsets + offsets[i];
        Ent *e  = &scriptSet->ents[i];
        e->name = names;
        e->data = d;
        names += *names + 1;
        i++;
    } while (i < scriptSet->cnt);
}
