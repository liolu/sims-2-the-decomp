#include "m2c.h"

typedef struct Func020ffcb0Node {
    struct Func020ffcb0Node *unk_00;
    struct Func020ffcb0Node *unk_04;
} Func020ffcb0Node;

/* Library function (cartridge files): unlinks file file and appends it to the end of the list that contains list. */
void FSi_AppendToList(Func020ffcb0Node *file, Func020ffcb0Node *list) {
    Func020ffcb0Node *following;
    Func020ffcb0Node *prev;
    Func020ffcb0Node *last;
    Func020ffcb0Node *next;

    last      = list;
    prev      = file->unk_00;
    following = file->unk_04;
    if (prev != NULL) {
        prev->unk_04 = following;
    }
    if (following != NULL) {
        following->unk_00 = prev;
    }
    next = last->unk_04;
    if (next != NULL) {
        do {
            last = next;
            next = next->unk_04;
        } while (next != NULL);
    }
    last->unk_04 = file;
    file->unk_00 = last;
    file->unk_04 = NULL;
}
