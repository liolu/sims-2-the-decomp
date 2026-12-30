/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_0200d0dc from children-of-mana/src/donor/func_0200d0dc.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
extern void UnwindStack(void *a, void *b, int d);
extern void __TransferControl(void *a, void *b, int x);

/* Handles an exception forbidden by the exception specification of the function: unwinds the stack, prepares the
 * data then jumps to the planned handler. */
void HandleUnexpected(char *a, void *b, char *c, int d) {
    char *buf;
    int off;

    UnwindStack(a, b, d);

    off                                    = *(int *) (c + 8);
    buf                                    = *(char **) (a + 0x18) + off;
    *(int *) (*(char **) (a + 0x18) + off) = *(int *) (a + 4);
    *(int *) (buf + 4)                     = *(int *) a;
    *(int *) (buf + 8)                     = *(int *) (a + 8);
    *(int *) (buf + 0x14)                  = d;

    __TransferControl(a, b, *(int *) b + *(int *) (c + 4));
}
