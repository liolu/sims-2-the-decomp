/* compiler: 1.2/sp2p3  */
/* func_02085424 from sims-2-the/src/auto/func_02085424.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef long s32;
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
extern u16 Room_GetModelCount(s32);
extern void CollisionFade_Dtor(void *);
extern void Mem_Delete(void *);
extern void Resource_ReleaseRef(void *);
extern void RoomScripts_Dtor(void *);
extern u16 Room_GetScriptFile(s32);
extern void RomBin_Unload(void);
extern u8 CScene_vtable[];

/* Complete destructor of CScene: releases models, wall groups, resource and scripts, and sets the room number back
 * to 0x21 (none). */
void *CScene_Dtor(S *self) {
    void *ptr;
    u16 i;

    self->vt = (void *) CScene_vtable;
    for (i = 0; i < Room_GetModelCount(self->f4); i++) {
        if (self->a[i] != ((void *) 0)) {
            if (self->a[i] != ((void *) 0)) {
                ((VA *) self->a[i])->f1();
            }
            self->a[i] = ((void *) 0);
        }
        ptr = self->b[i];
        if (ptr != ((void *) 0)) {
            if (ptr != ((void *) 0)) {
                CollisionFade_Dtor(ptr);
                Mem_Delete(ptr);
            }
            self->b[i] = ((void *) 0);
        }
    }
    ptr = self->f38;
    if (ptr != ((void *) 0)) {
        if (ptr != ((void *) 0)) {
            Resource_ReleaseRef(ptr);
            Mem_Delete(ptr);
        }
        self->f38 = ((void *) 0);
    }
    ptr = self->f3c;
    if (ptr != ((void *) 0)) {
        if (ptr != ((void *) 0)) {
            RoomScripts_Dtor(ptr);
            Mem_Delete(ptr);
        }
        self->f3c = ((void *) 0);
    }
    Room_GetScriptFile(self->f4);
    RomBin_Unload();
    self->f4 = 0x21;
    return self;
}
}
