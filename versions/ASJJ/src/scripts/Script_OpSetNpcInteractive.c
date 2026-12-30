/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct Mode0203f96c {
    s32 unk0;
    s32 state;
} Mode0203f96c;

typedef struct Sub0203f96c {
    u8 unk0[0x1C];
    u8 active;
} Sub0203f96c;

typedef struct Obj0203f96c {
    u8 unk0[0xA];
    u16 id;
    u16 kind;
    u16 type;
    u8 unk10[0x120];
    Sub0203f96c *sub;
} Obj0203f96c;

typedef struct Node0203f96c {
    Obj0203f96c *obj;
    struct Node0203f96c *next;
} Node0203f96c;

typedef struct Entry027e0014 {
    u8 unk0[0x34];
} Entry027e0014;

extern Entry027e0014 gActorLists[];
extern s32 gScreen;
extern CPopupManager *gGame;
Node0203f96c *CListManager_GetHead(void *);
void GPMenu_CCore_RemoveTarget(Mode0203f96c *, Obj0203f96c *);

static inline s32 GetModeState(Mode0203f96c *mode) {
    if (mode != NULL) {
        return mode->state;
    }
    return 0x32;
}

/* Script command 0x4C: enables or disables (p1) the interaction of NPC p0 in the room, byte +0x1C of its
 * interaction. */
void Script_OpSetNpcInteractive(s32 context, u8 *params) {
    Node0203f96c *node = CListManager_GetHead(&gActorLists[gScreen]);
    if (node == NULL) {
        return;
    }
    do {
        Obj0203f96c *obj = node->obj;
        if (obj->type == 4 && obj->kind == 2 && params[0] == obj->id && obj->sub != NULL) {
            obj->sub->active = params[1] ? 1 : 0;
            if (obj->sub->active == 0 && GetModeState((Mode0203f96c *) gGame->menuBottom) == 12) {
                GPMenu_CCore_RemoveTarget((Mode0203f96c *) gGame->menuBottom, obj);
            }
        }
        node = node->next;
    } while (node != NULL);
}
