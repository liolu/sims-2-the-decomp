/* compiler: 1.2/sp2p3  */
/* CControllerManager_SendMessage from sims-2-the/src/auto/CControllerManager_SendMessage.cpp (same code in another game of
 * this workspace), reused by tools/donor_match.py */
typedef long s32;
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual s32 f7(s32, s32);
    virtual VA **f8(VA *, s32);
    virtual VA **f9(VA *, s32);
};
extern "C" {
extern VA **CListManager_GetTail(VA *);
extern VA **CListManager_GetHead(VA *);

/* Sends a message to the controllers through OnMessage: flag 1 = to all, 2 = starting from the head. A reply of 2
 * stops the sending. */
void CControllerManager_SendMessage(VA **self, s32 arg1, s32 messageArg, s32 sendFlags) {
    VA **cur;
    VA **next;
    s32 fromHead;
    s32 toAll;

    fromHead = sendFlags & 2;
    if (fromHead != 0) {
        cur = CListManager_GetHead(*self);
    } else {
        cur = CListManager_GetTail(*self);
    }
    if (cur == ((void *) 0)) {
        return;
    }
    toAll = sendFlags & 1;
    do {
        if (fromHead != 0) {
            next = (*self)->f8((VA *) cur, 0);
        } else {
            next = (*self)->f9((VA *) cur, 0);
        }
        if ((*cur)->f7(arg1, messageArg) == 2 && toAll == 0) {
            return;
        }
        cur = next;
    } while (cur != ((void *) 0));
}
}
