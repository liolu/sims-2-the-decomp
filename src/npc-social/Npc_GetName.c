/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02082810Obj {
    u8 unk_00[0x18];
    u16 unk_18;
} Func02082810Obj;

M2C_UNK Text_GetString(s32);

/* Returns the name of NPC npc: text 0x143 + id of the record (+0x18). */
void Npc_GetName(void *npc) {
    Func02082810Obj *record = npc;

    Text_GetString(record->unk_18 + 0x143);
}
