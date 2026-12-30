/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *data;
    u16 count;
} Ent;

typedef struct {
    Ent a[2]; /* 6-byte items, modes 0 and 1 */
    Ent b[1]; /* 12-byte items, modes 2 and up */
} Tbl;

typedef struct {
    u8 first;
    u8 item;
} Sel;

typedef struct {
    Sel sel[6];
} Page;

typedef struct {
    u8 pad0[0x28];
    Page page[4];
    u8 pad58[0x76 - 0x58];
    u16 cur;
} State;

typedef struct {
    void *vt;
    State *st;
    u32 f8;
    u32 fc;
    Tbl *tbl;
    u16 mode;
} Obj;

void CCreateASim_Threads_ApplyPiece(Obj *o, u8 *item);
void CCreateASim_Threads_ApplyOutfit(Obj *o, u8 *item);

/* Applies item index of the current category: top or bottom (0, 1), reapplying the other piece, or a complete
 * outfit (2 to 5). */
void CCreateASim_Threads_ApplyItem(Obj *self, s32 index) {
    u16 category = self->mode;

    if (category <= 1) {
        if (index >= self->tbl->a[category].count) {
            return;
        }
        CCreateASim_Threads_ApplyPiece(self, self->tbl->a[category].data + index * 6);
        {
            State *menu       = self->st;
            u32 cur           = menu->cur;
            u32 otherCategory = self->mode ^ 1;

            /* Emits no code, but the register allocation needs it: probably a range check compiled out of the release build.
             */
            if (self->tbl->a[otherCategory].count != 0 &&
                menu->page[cur].sel[otherCategory].item >= self->tbl->a[otherCategory].count) {
            }
            CCreateASim_Threads_ApplyPiece(self,
                                           self->tbl->a[otherCategory].data + menu->page[cur].sel[otherCategory].item * 6);
        }
    } else {
        if (index >= self->tbl->b[category - 2].count) {
            return;
        }
        CCreateASim_Threads_ApplyOutfit(self, self->tbl->b[category - 2].data + index * 12);
    }
}
