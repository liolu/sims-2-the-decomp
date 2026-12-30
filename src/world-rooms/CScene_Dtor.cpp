/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};

typedef struct {
    void *vt;
    s32 f4;
    void *a[6];
    void *b[6];
    void *f38;
    void *f3c;
} S;

extern "C" {
u16 Room_GetModelCount(s32);
void CollisionFade_Dtor(void *);
void Mem_Delete(void *);
void Resource_ReleaseRef(void *);
void RoomScripts_Dtor(void *);
u16 Room_GetScriptFile(s32);
void RomBin_Unload(void);
extern u8 CScene_vtable[];

/* Complete destructor of CScene: releases models, wall groups, resource and scripts, and sets the room number back
 * to 0x21 (none). */
void *CScene_Dtor(S *self) {
    void *ptr;
    u16 i;

    self->vt = (void *) CScene_vtable;
    for (i = 0; i < Room_GetModelCount(self->f4); i++) {
        if (self->a[i] != NULL) {
            if (self->a[i] != NULL) {
                ((VA *) self->a[i])->f1();
            }
            self->a[i] = NULL;
        }
        ptr = self->b[i];
        if (ptr != NULL) {
            if (ptr != NULL) {
                CollisionFade_Dtor(ptr);
                Mem_Delete(ptr);
            }
            self->b[i] = NULL;
        }
    }
    ptr = self->f38;
    if (ptr != NULL) {
        if (ptr != NULL) {
            Resource_ReleaseRef(ptr);
            Mem_Delete(ptr);
        }
        self->f38 = NULL;
    }
    ptr = self->f3c;
    if (ptr != NULL) {
        if (ptr != NULL) {
            RoomScripts_Dtor(ptr);
            Mem_Delete(ptr);
        }
        self->f3c = NULL;
    }
    Room_GetScriptFile(self->f4);
    RomBin_Unload();
    self->f4 = 0x21;
    return self;
}
}
