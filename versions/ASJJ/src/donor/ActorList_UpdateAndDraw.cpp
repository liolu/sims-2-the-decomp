/* compiler: 1.2/sp2p3  */
/* ActorList_UpdateAndDraw from sims-2-the/src/auto/ActorList_UpdateAndDraw.cpp (same code in another game of this workspace),
 * reused by tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;
typedef unsigned long u32;
struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    u32 flags;
};
struct Node {
    Obj *o;
    Node *n4;
    Node *n8;
};
extern "C" {
extern void ActorList_DrawShadows(s32);
extern void ActorList_UpdateAttachedObjects(s32);
extern void ActorList_ResolveMovement(s32, void *);
extern Node *CListManager_GetTail(s32);
extern Node *CListManager_GetHead(s32);
extern void Oam_UpdateAffineMatrices();
extern s32 data_02138d60[];
extern u8 data_02138ddc[];
extern u8 gActorLists[];
extern s32 gScreen;
extern u32 data_027e0004;

/* Processes actor list actorList: removes actors flagged 0x82, updates the unpaused ones (0x2000000), resolves
 * movement, then draws visible actors, shadows and sprites when drawMode is set. */
s32 ActorList_UpdateAndDraw(s32 actorList, s32 drawMode) {
    Node *node;
    s32 removeHead;
    s32 i;
    Node *otherNode;
    Obj *actor;
    u32 actorFlags;
    i                = gScreen;
    removeHead       = 0;
    data_02138d60[i] = 0;
    node             = CListManager_GetHead(actorList);
    if (node != 0) {
        do {
            actor = node->o;
            if ((actor->flags & 0x82) == 0x82) {
                otherNode = node->n8;
                if (otherNode == 0) {
                    removeHead = 1;
                } else {
                    node = otherNode;
                    if (actor != 0) {
                        actor->v1();
                    }
                }
            }
            node = node->n4;
        } while (node != 0);
    }
    if (removeHead != 0) {
        actor = CListManager_GetHead(actorList)->o;
        if (actor != 0) {
            actor->v1();
        }
    }
    node = CListManager_GetTail(actorList);
    if (node != 0) {
        do {
            otherNode = node->n8;
            actor     = node->o;
            if ((actor->flags & 0x2000000) != 0x2000000) {
                actor->v2();
            }
            node = otherNode;
        } while (otherNode != 0);
    }
    if (!(data_027e0004 & (0x4000 << gScreen))) {
        s32 t = data_02138d60[gScreen];
        if (t != 0 && actorList == (s32) (gScreen * 0x34 + (s32) gActorLists)) {
            ActorList_ResolveMovement(t, data_02138ddc + (gScreen << 7));
        }
    }
    if (drawMode == 0) {
        return 0;
    }
    ActorList_UpdateAttachedObjects(actorList);
    node = CListManager_GetHead(actorList);
    if (node != 0) {
        do {
            otherNode  = node->n4;
            actor      = node->o;
            actorFlags = actor->flags;
            if ((actorFlags & 0x10008000) != 0) {
                if ((actorFlags & 1) != 0) {
                    if ((actorFlags & 2) == 0) {
                        actor->v3();
                    }
                }
            }
            node = otherNode;
        } while (otherNode != 0);
    }
    ActorList_DrawShadows(actorList);
    if (drawMode == 1) {
        Oam_UpdateAffineMatrices();
    }
    return 0;
}
}
