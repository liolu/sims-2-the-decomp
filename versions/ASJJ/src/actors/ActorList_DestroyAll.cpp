/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
};
extern "C" void *CListManager_GetHead(void);
extern "C" void ActorList_UpdateAndDraw(s32, s32);
extern "C" s32 gScreen;
extern "C" u8 gActorLists;

/* Destroys every actor in list actorList, leaves it empty, then updates the current screen's actor list. */
extern "C" void ActorList_DestroyAll(void **actorList) {
    void *node;
    void *nextNode;
    void **actor;
    node = CListManager_GetHead();
    if (node != NULL) {
        do {
            nextNode = ((void **) node)[1];
            actor    = *(void ***) node;
            if (actor != NULL) {
                (*(void (**)(void *))((*(u8 **) actor) + 4))(actor);
            }
            node = nextNode;
        } while (nextNode != NULL);
    }
    ((VA *) actorList)->f7();
    ActorList_UpdateAndDraw(gScreen * 0x34 + (s32) &gActorLists, 1);
}
