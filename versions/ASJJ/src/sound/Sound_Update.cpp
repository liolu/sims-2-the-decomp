/* compiler: 1.2/sp2p3 */
#include "game.h"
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
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
};

struct Rot3 {
    Fx32 x, y, z;
    Rot3() {}
    Rot3 &operator=(const Rot3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator==(const Rot3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct V3 {
    s32 x, y, z;
};

struct Camera {
    V3 pos;
    Rot3 tgt;
    Vec3 scale;
    u8 m[0x30];
    V3 v54;
    u8 pad60[4];
    u8 dirty;
    void SetTgt(const Rot3 &p) {
        if (!(p == tgt)) {
            tgt   = p;
            dirty = 1;
        }
    }
};

struct Thing {
    u8 pad[0x78];
    Rot3 pos;
};

struct G {
    u8 pad0[0xC];
    s32 f0c;
    u8 pad10[0x61C - 0x10];
    Rot3 v61c;
    Vec3 v628;
};

struct Flags {
    u8 pad[0xB];
    volatile u8 f0b;
};

extern "C" {
extern Flags gSound;
extern GameWorld *gWorld;
extern G gSoundMixer;
extern u8 data_02139aa0[];
void Vec3_Clear(void *);
void Vec3_CtorZero(void *);
void Fx_FromInt(void *, s32);
void Vec3_Set(void *, void *, void *, void *);
void Mtx_CtorEmpty(void *);
void MTX_Identity44_(void *);
void MTX_ScaleApply44(void *, void *, s32, s32, s32);
void Mtx_SetRotation(void *, void *);
void Mtx_TransformPoint44(void *, void *, void *);
void Music_FreeFinishedSlots(void);
void SoundVoice_ReleaseFinished(void);
void SoundMixer_Mix(void);
}

extern "C" {

/* Per-frame sound update: places the listener at the player position, computes its right axis from the camera
 * orientation and frees finished players and sounds. */
void Sound_Update(void) {
    Thing *hero;

    if (gSound.f0b & 8) {
        return;
    }
    gSound.f0b |= 0x80;
    hero = (Thing *) gWorld->player;
    if (hero != 0) {
        const Rot3 &p    = hero->pos;
        gSoundMixer.v61c = p;
    }
    Camera listenerCam;
    Fx32 c[3];
    Vec3_Clear(&listenerCam.pos);
    Vec3_CtorZero(&listenerCam.tgt);
    Fx_FromInt(&c[2], 1);
    Fx_FromInt(&c[1], 1);
    Fx_FromInt(&c[0], 1);
    Vec3_Set(&listenerCam.scale, &c[0], &c[1], &c[2]);
    Mtx_CtorEmpty(listenerCam.m);
    listenerCam.dirty = 1;
    const Rot3 &q     = *(const Rot3 *) data_02139aa0;
    listenerCam.SetTgt(q);
    Vec3 rightAxis;
    Vec3 up(0x1000, 0, 0);
    if (listenerCam.dirty == 1) {
        listenerCam.dirty = 0;
        MTX_Identity44_(listenerCam.m);
        const Vec3 &s = listenerCam.scale;
        MTX_ScaleApply44(listenerCam.m, listenerCam.m, s.x.v, s.y.v, s.z.v);
        Mtx_SetRotation(listenerCam.m, &listenerCam.tgt);
        listenerCam.v54 = listenerCam.pos;
    }
    Mtx_TransformPoint44(&rightAxis, listenerCam.m, &up);
    gSoundMixer.v628 = rightAxis;
    Music_FreeFinishedSlots();
    SoundVoice_ReleaseFinished();
    if (!(gSound.f0b & 0x80)) {
        return;
    }
    if ((gSound.f0b & 0x40) && !(gSoundMixer.f0c & 0xC)) {
        SoundMixer_Mix();
    }
    gSound.f0b &= ~0xC0;
}
}
