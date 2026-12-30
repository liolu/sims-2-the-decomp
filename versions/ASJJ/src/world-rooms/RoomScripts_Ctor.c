/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 **a;
    u8 *b;
    u8 *base;
    u8 *cur;
    u16 sel;
    u16 n1;
    u16 n2;
} Obj;

void *Mem_NewArray(s32, s32, s32);
void Mem_Set(void *, s32, s32);
void *__cxa_vec_newinit(void *, s32, s32, s32, void *, void *);
void ScriptSet_Load(void *, Obj *, u16 *);
void RoomScripts_EntranceCtor(void);
void ScriptSet_Ctor(void);
void ScriptSet_Dtor(void);

/* Reads the room file data: entrances, common script set 0 and set sel chosen by the current mission. */
Obj *RoomScripts_Ctor(Obj *self, u8 *data, u16 sel) {
    u16 *setData;
    u32 i;
    s32 loadedCount;
    u16 j;

    self->a    = 0;
    self->b    = 0;
    self->sel  = sel;
    self->n1   = 0;
    self->n2   = 0;
    self->n2   = data[0];
    self->n1   = data[1];
    self->cur  = Mem_NewArray(0x800, 3, 4);
    self->base = self->cur;
    Mem_Set(self->base, 0, 0x800);
    if (self->n1 != 0) {
        self->a = __cxa_vec_newinit(self->cur, self->n1, 4, 0, RoomScripts_EntranceCtor, 0);
        self->cur += self->n1 * 4 + 8;
        for (i = 0; i < self->n1; i++) {
            self->a[i] = data + 4 + i * 0x10;
        }
    }
    setData = (u16 *) (data + *(u16 *) (data + 2) + 4);
    if (self->n2 != 0) {
        self->b = __cxa_vec_newinit(self->cur, 2, 0x24, 8, ScriptSet_Ctor, ScriptSet_Dtor);
        self->cur += 0x50;
        loadedCount = 0;
        for (j = 0; j < self->n2; j++) {
            if (j == 0 || j == self->sel) {
                ScriptSet_Load(self->b + loadedCount++ * 0x24, self, setData);
            }
            setData = (u16 *) ((u8 *) setData + *setData);
        }
    }
    return self;
}
