/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Cam {
    Vec3 pos;
    u8 pad0c[0x64 - 0xc];
    u8 dirty;
    u8 pad65[0x264 - 0x65];
    s32 state;
    s32 prev;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Grid {
    u8 cell[32][48];
    s32 f600;
    u8 f604;
    u8 f605;
    u8 f606;
};

struct Ent {
    u8 pad[0x300];
    u8 f300;
    u8 f301;
};

struct VObj {
    virtual void f0();
    virtual void f1();
};

struct Ctx {
    u8 pad[0x130];
    VObj *f130;
};

struct Obj {
    void *vt;
    Ctx *f4;
    u8 pad8[0x28 - 0x8];
    s32 idx;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    Grid *grid;
    u8 pad34[0x3c - 0x34];
    Vec3 pos;
    s32 f48;
    u8 *f4c;
};

extern "C" {
extern Cam gCamera;
extern Ent gPaintings[];
extern s32 gGame;
void CArtGalleryPaintingController_UploadTexture(Obj *);
void Camera_OnStateChange(Cam *);
u8 Random_GetUpTo(s32);
void Painting_Pack(Grid *, Ent *);
void *Mem_New(s32, s32, s32);
VObj *CInteractablePainting_Ctor(void *, Ctx *, s32);
void CControllerManager_KillByType(void *, s32, s32);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void Game_OpenMenuOnOtherScreen(s32, s32, s32, s32, s32);

/* Refreshes the picture while painting; at the end, saves pixels and palette, restores the camera and menu 0xC,
 * and recreates the interaction. */
void CArtGalleryPaintingController_Update(Obj *self) {
    Ent *painting;
    void *interact;

    if (self->f2c == 0) {
        return;
    }
    CArtGalleryPaintingController_UploadTexture(self);
    if (self->grid->f606 != 0) {
        return;
    }
    gCamera.SetPos(self->pos);
    gCamera.prev = gCamera.state;
    gCamera.state--;
    Camera_OnStateChange(&gCamera);
    self->f2c = 0;
    self->f2d = 1;
    painting  = &gPaintings[self->idx];
    painting->f300 |= 1;
    painting->f300 |= 2;
    painting->f300 = (painting->f300 & 7) | (Random_GetUpTo(4) << 3);
    painting->f301 = self->grid->f605;
    Painting_Pack(self->grid, painting);
    if (self->f4->f130 != 0) {
        self->f4->f130->f1();
    }
    interact = Mem_New(0x3C, 0, 4);
    if (interact != 0) {
        interact = CInteractablePainting_Ctor(interact, self->f4, self->idx);
    }
    self->f4->f130 = (VObj *) interact;
    CControllerManager_KillByType(self->f4c + 0xE0, 4, 0);
    Actor_PlayAnim(self->f4c, 0, 1, 1, 0);
    Game_OpenMenuOnOtherScreen(gGame, 0xC, 0, 0, 0);
}
}
