/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct Item02019548 {
    u8 unk0[4];
    u32 flags;
} Item02019548;

typedef struct Group02019548 {
    u8 colors[0x38];
    s32 counts[7];
    s32 count;
} Group02019548;

typedef struct List02019548 {
    Group02019548 groups[8];
    u8 unk2C0[0x20];
    s32 current;
    Item02019548 *items[1];
} List02019548;

extern GameState *gState;
void Hotel_RemoveObjectFromCurrentRoom(void *, s32);

static inline s32 FindItem(List02019548 *list, Item02019548 *item) {
    s32 i;
    for (i = 0; i < list->groups[list->current].count; i++) {
        if (list->items[i] == item) {
            return i;
        }
    }
    return -1;
}

/* Marks the targeted actor (+0x28, otherwise its own) for removal (flags 0x82) and, if +0x2C is set, removes it
 * from the room table at State +0x41F8. */
void CKillController_Update(CKillController *self) {
    Item02019548 *victim = *(Item02019548 **) (((u8 *) self) + 0x28);
    if (victim == NULL) {
        victim = *(Item02019548 **) (((u8 *) self) + 4);
    }
    victim->flags |= 0x82;
    if (self->removeFromRoom != 0) {
        List02019548 *rooms = (List02019548 *) gState->hotel;
        s32 index           = FindItem(rooms, victim);
        if (index >= 0) {
            Hotel_RemoveObjectFromCurrentRoom(rooms, index);
        }
    }
    self->finished = 1;
}
