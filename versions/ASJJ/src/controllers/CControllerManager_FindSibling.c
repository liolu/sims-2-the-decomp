/* compiler: 1.2/sp2p3 */
typedef struct {
    int a, b, c, id;
} O;
typedef struct M {
    O *o;
    struct M *volatile n;
    int x;
    struct M *volatile p;
} M;

/* Starting at node node, finds the next node whose controller has id wantedId. direction picks the walk direction. */
void *CControllerManager_FindSibling(void *self, void *node, int wantedId, int direction) {
    M *p = (M *) node;
    if (p == 0) {
        return 0;
    }
    switch (direction) {
        case 0:
            if (p->n != 0) {
                do {
                    p = p->n;
                    if (p->o->id == wantedId) {
                        return p;
                    }
                } while (p->n != 0);
            }
            break;
        case 1:
            if (p->p != 0) {
                do {
                    p = p->p;
                    if (p->o->id == wantedId) {
                        return p;
                    }
                } while (p->p != 0);
            }
            break;
    }
    return 0;
}
