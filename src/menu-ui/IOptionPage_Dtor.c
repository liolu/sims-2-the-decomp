/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func020562ACChild Func020562ACChild;

typedef struct Func020562ACChildVtable {
    void (*unk_00)(Func020562ACChild *);
    void (*unk_04)(Func020562ACChild *);
} Func020562ACChildVtable;

struct Func020562ACChild {
    Func020562ACChildVtable *unk_00;
};

typedef struct Func020562ACObj {
    M2C_UNK *unk_00;
    s32 unk_04;
    Func020562ACChild *unk_08;
} Func020562ACObj;

/* Destructor of the options page base: destroys the title text actor (+8) without freeing the object. */
void *IOptionPage_Dtor(void *self) {
    Func020562ACObj *page = self;
    Func020562ACChild *title;

    page->unk_00 = &IOptionPage_vtable;
    title        = page->unk_08;
    if (title != NULL) {
        title->unk_00->unk_04(title);
    }
    return page;
}
