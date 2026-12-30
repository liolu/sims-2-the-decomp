/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 CNoteMenu_vtable;
void CMenu_Ctor(void *, s32, s32, s32, s32);

/* Constructor of the note menu (menu 33): textId = text number, actor = actor to notify, groupAndScript = group to
 * spawn (low byte) and script to run (next byte). */
void *CNoteMenu_Ctor(void *self, s32 textId, s32 actor, s32 groupAndScript) {
    CNoteMenu *bytes;
    ((u8 *) bytes) = (u8 *) self;
    CMenu_Ctor(self, 33, textId, actor, groupAndScript);
    bytes->vtable                  = &CNoteMenu_vtable;
    bytes->button                  = 0;
    *(s32 *) (((u8 *) bytes) + 40) = actor;
    bytes->textId                  = (u16) textId;
    bytes->spawnGroupId            = (u8) groupAndScript;
    bytes->scriptId                = (u8) ((u32) groupAndScript >> 8);
    return self;
}
