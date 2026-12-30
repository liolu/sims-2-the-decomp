/* compiler: 1.2/sp2p3 -O4,s */
#include "classes.h"
#include "m2c.h"

typedef struct VObj VObj;
typedef struct {
    u8 unk_00[0x1C];
    u8 *(*get)(VObj *);
} VTbl;
struct VObj {
    VTbl *vt;
};
struct List {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual s32 f6(void *);
};
typedef struct {
    u8 unk_00[0x130];
    VObj *obj;
} Ent;
typedef struct Node {
    Ent *ent;
    s32 state;
    s32 next_state;
} Node;
typedef struct Link {
    Node *node;
    struct Link *next;
} Link;

extern "C" void *CListManager_GetHead(void *);
extern "C" void GPMenu_CCore_SetPortrait(void *, u16, u16);
extern "C" void GPMenu_CTabInteract_ResetActions(void *);
extern "C" void GPMenu_CTabInteract_DrawTargetName(void *);
extern "C" Node *GPMenu_CTabInteract_FindNextTarget(void *, s32);
extern "C" u8 *gGame;

/* Applies the result of DoAction (result): 1 disables action action, 2 locks everything, 3 removes the target, 4
 * unlocks, 5 keeps only this target, 6 locks. */
extern "C" void GPMenu_CTabInteract_HandleActionResult(u8 *self, u32 result, s32 action) {
    s32 i;
    s32 nodeRef;
    Node *targetItem;
    Link *link;
    List *list;
    VObj *interaction;
    u8 *portrait;

    switch (result) {
        case 1:
            (*(u8 **) (self + 0x6C + action * 4))[0x94] = 1;
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                (*(u8 **) (self + 0x6C + i * 4))[0x94] = 1;
            }
            ((GPMenu_CTabInteract *) self)->hasAllowedAction              = 0;
            *(s32 *) ((u8 *) ((GPMenu_CTabInteract *) self)->core + 0x6C) = 2;
            break;
        case 3:
            nodeRef                = ((List *) (self + 0x298))->f6(((GPMenu_CTabInteract *) self)->currentTarget);
            targetItem             = (Node *) ((GPMenu_CTabInteract *) self)->currentTarget;
            targetItem->state      = 2;
            targetItem->next_state = 6;
            ((GPMenu_CTabInteract *) self)->currentTarget = GPMenu_CTabInteract_FindNextTarget(self, nodeRef);
            break;
        case 4:
            *(s32 *) ((u8 *) ((GPMenu_CTabInteract *) self)->core + 0x6C) = 0;

            if (*(s32 *) (gGame + 8) == 0) {
                targetItem = (Node *) ((GPMenu_CTabInteract *) self)->currentTarget;
                if (targetItem == NULL || (interaction = targetItem->ent->obj) == NULL || targetItem->state == 2) {
                    GPMenu_CCore_SetPortrait(((GPMenu_CTabInteract *) self)->core, 0xFFFF, 0xFFFF);
                } else {
                    portrait = interaction->vt->get(interaction);
                    GPMenu_CCore_SetPortrait(((GPMenu_CTabInteract *) self)->core, *(u16 *) (portrait + 0xA),
                                             *(u16 *) (portrait + 0xC));
                }
                GPMenu_CTabInteract_ResetActions(self);
                GPMenu_CTabInteract_DrawTargetName(self);
            } else {
                ((GPMenu_CTabInteract *) self)->needsRefresh = 1;
            }
            break;
        case 5:
            link = (Link *) CListManager_GetHead(self + 0x298);
            if (link != NULL) {
                do {
                    targetItem = link->node;
                    if (targetItem != (Node *) ((GPMenu_CTabInteract *) self)->currentTarget) {
                        targetItem->state      = 2;
                        targetItem->next_state = 6;
                    }
                    link = link->next;
                } while (link != NULL);
            }
            *(s32 *) ((u8 *) ((GPMenu_CTabInteract *) self)->core + 0x6C) = 1;

            if (*(s32 *) (gGame + 8) == 0) {
                targetItem = (Node *) ((GPMenu_CTabInteract *) self)->currentTarget;
                if (targetItem == NULL || (interaction = targetItem->ent->obj) == NULL || targetItem->state == 2) {
                    GPMenu_CCore_SetPortrait(((GPMenu_CTabInteract *) self)->core, 0xFFFF, 0xFFFF);
                } else {
                    portrait = interaction->vt->get(interaction);
                    GPMenu_CCore_SetPortrait(((GPMenu_CTabInteract *) self)->core, *(u16 *) (portrait + 0xA),
                                             *(u16 *) (portrait + 0xC));
                }
                GPMenu_CTabInteract_ResetActions(self);
                GPMenu_CTabInteract_DrawTargetName(self);
            } else {
                ((GPMenu_CTabInteract *) self)->needsRefresh = 1;
            }
            break;
        case 6:
            *(s32 *) ((u8 *) ((GPMenu_CTabInteract *) self)->core + 0x6C) = 2;
            break;
    }
    ((GPMenu_CTabInteract *) self)->needsRebuild = *(s32 *) ((u8 *) ((GPMenu_CTabInteract *) self)->core + 0x6C) == 0 ? 1 : 0;
}
