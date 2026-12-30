/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

typedef struct {
    s32 x, y, z;
} Vec;

typedef struct {
    s32 m[4][4];
} Mtx44;

typedef struct Cam {
    Vec pos;
    Vec rot;
    Vec scale;
    Mtx44 mtx;
    u8 dirty;
} Cam;

typedef struct {
    s16 x, y, z;
    u8 pad[6];
} PathPt;

typedef struct Ctl {
    Vec pos;
    Vec rot;
    u8 pad18[0x64 - 0x18];
    u8 dirty;
    u8 pad65[0x88 - 0x65];
    u8 f88[0x238 - 0x88];
    Cam *cam;
    Vec *target;
    Vec ofs;
    u8 pad24c[0x264 - 0x24c];
    s32 state;
    u8 pad268[0x288 - 0x268];
    Vec look;
    u8 pad294[0x2a4 - 0x294];
    s32 speed;
    u8 pad2a8[0x2b4 - 0x2a8];
    PathPt *path;
    u8 b2b8;
    u8 b2b9;
    u8 loop;
    u8 b2bb;
    u8 b2bc;
    u8 count;
    u8 idx;
} Ctl;

extern s32 gFxZero;
extern u8 *gRenderer;
void Camera_UpdateOrbit(Ctl *);
void Camera_UpdateReturnToOrbit(Ctl *);
void Camera_UpdateLookTransition(Ctl *);
s64 _ll_sdiv(s64, s64);
void MTX_Identity44_(Mtx44 *);
void MTX_ScaleApply44(Mtx44 *, Mtx44 *, s32, s32, s32);
void Mtx_SetRotation(Mtx44 *, Vec *);
void Mtx_TransformPoint44(void *, Mtx44 *, void *);
void Vec3_Length(void *, void *);
void Vec3_Normalize(void *);
void Camera_LookAt(Ctl *, Vec *);
void Camera_UpdateShake(Ctl *);
void Camera_SyncView(Ctl *);
void View3D_Copy(u8 *, u8 *);

static inline s32 Add(s32 a, s32 b) {
    return a + b;
}

static inline void CamUpdate(Cam *c) {
    if (c->dirty == 1) {
        Vec *s;
        c->dirty = 0;
        MTX_Identity44_(&c->mtx);
        s = &c->scale;
        MTX_ScaleApply44(&c->mtx, &c->mtx, s->x, s->y, s->z);
        Mtx_SetRotation(&c->mtx, &c->rot);
        c->mtx.m[3][0] = c->pos.x;
        c->mtx.m[3][1] = c->pos.y;
        c->mtx.m[3][2] = c->pos.z;
    }
}

/* Runs the camera state (+0x264): 1 and 4 fixed, 3 orbit, 5 and 8 attached to actor +0x238, 6 look transition, 7
 * path, 9 return; then shake and send to the 3D engine. */
void Camera_UpdateState(Ctl *camera) {
    u8 frameBuf[0x200];
    s32 lookAtTarget;
    s32 v;
    s32 a;
    s32 r;
    s32 k;
    s32 b;
    s32 c;
    s32 changed;
    s32 x;
    s32 y;
    s32 z;
    s32 s;
    u32 pointIndex;
    Cam *cam;
    Vec *p;
    PathPt *lastPoint;

    lookAtTarget = 1;
    switch (camera->state) {
        case 1:
            lookAtTarget = 0;
            break;
        case 3:
            Camera_UpdateOrbit(camera);
            lookAtTarget = 0;
            break;
        case 4:
            lookAtTarget = 0;
            break;
        case 5:
            if (camera->cam != 0) {
                lookAtTarget                = 0;
                *(s32 *) (frameBuf + 0x184) = 0;
                *(s32 *) (frameBuf + 0x188) = 0;
                *(s32 *) (frameBuf + 0x18c) = 0;
                *(s32 *) (frameBuf + 0x184) = gFxZero;
                v                           = 0x28000;
                *(s32 *) (frameBuf + 0x4)   = v;
                *(s32 *) (frameBuf + 0x38)  = v;
                *(s32 *) (frameBuf + 0x188) = v;
                v                           = -0x19000;
                *(s32 *) (frameBuf + 0x8)   = v;
                *(s32 *) (frameBuf + 0x3c)  = v;
                *(s32 *) (frameBuf + 0x18c) = v;
                cam                         = camera->cam;
                p                           = &cam->rot;
                v                           = p->x;
                *(s32 *) (frameBuf + 0x60)  = v;
                *(s32 *) (frameBuf + 0x190) = v;
                v                           = p->y;
                *(s32 *) (frameBuf + 0x64)  = v;
                *(s32 *) (frameBuf + 0x194) = v;
                v                           = p->z;
                *(s32 *) (frameBuf + 0x68)  = v;
                *(s32 *) (frameBuf + 0x198) = v;
                a                           = -0x2d000;
                *(s32 *) (frameBuf + 0x10)  = a;
                *(s32 *) (frameBuf + 0x6c)  = a;
                k                           = 0x3243;
                r                           = _ll_sdiv((s64) a * 0x3243, 0xb4000);
                *(s32 *) (frameBuf + 0xc)   = r;
                *(s32 *) (frameBuf + 0x40)  = r;
                *(s32 *) (frameBuf + 0x190) = r;
                a                           = 0xb4000;
                *(s32 *) (frameBuf + 0x18)  = a;
                *(s32 *) (frameBuf + 0x70)  = a;
                k                           = 0x3243;
                r                           = _ll_sdiv((s64) a * 0x3243, 0xb4000);
                *(s32 *) (frameBuf + 0x14)  = r;
                *(s32 *) (frameBuf + 0x44)  = r;
                y                           = *(s32 *) (frameBuf + 0x194) + r;
                *(s32 *) (frameBuf + 0x194) = y;
                c                           = 0;
                b                           = c;
                v                           = camera->rot.x;
                *(s32 *) (frameBuf + 0x148) = v;
                if (*(s32 *) (frameBuf + 0x190) == v) {
                    v                           = camera->rot.y;
                    *(s32 *) (frameBuf + 0x14c) = v;
                    if (y == v) {
                        b = 1;
                    }
                }
                if (b != 0) {
                    v                           = camera->rot.z;
                    *(s32 *) (frameBuf + 0x150) = v;
                    if (*(s32 *) (frameBuf + 0x198) == v) {
                        c = 1;
                    }
                }
                if (c == 0) {
                    v                           = *(s32 *) (frameBuf + 0x190);
                    *(s32 *) (frameBuf + 0x154) = v;
                    camera->rot.x               = v;
                    v                           = *(s32 *) (frameBuf + 0x194);
                    *(s32 *) (frameBuf + 0x158) = v;
                    camera->rot.y               = v;
                    v                           = *(s32 *) (frameBuf + 0x198);
                    *(s32 *) (frameBuf + 0x15c) = v;
                    camera->rot.z               = v;
                    camera->dirty               = 1;
                }
                cam = camera->cam;
                CamUpdate(cam);
                Mtx_TransformPoint44((frameBuf + 0x1d8), &cam->mtx, (frameBuf + 0x184));
                v                          = camera->pos.x;
                a                          = *(s32 *) (frameBuf + 0x1d8);
                *(s32 *) (frameBuf + 0xc4) = v;
                x                          = *(u32 *) (frameBuf + 0x1d8);
                if (a != v) {
                    goto T5;
                }
                v                          = camera->pos.y;
                *(s32 *) (frameBuf + 0xc8) = v;
                if (*(s32 *) (frameBuf + 0x1dc) != v) {
                    goto T5;
                }
                v                          = camera->pos.z;
                *(s32 *) (frameBuf + 0xcc) = v;
                if (*(s32 *) (frameBuf + 0x1e0) == v) {
                    goto F5;
                }
            T5:
                changed = 1;
                goto J5;
            F5:
                changed = 0;
            J5:
                if (changed != 0) {
                    camera->pos.x              = x;
                    v                          = *(s32 *) (frameBuf + 0x1dc);
                    *(s32 *) (frameBuf + 0xd0) = v;
                    camera->pos.y              = v;
                    v                          = *(s32 *) (frameBuf + 0x1e0);
                    *(s32 *) (frameBuf + 0xd4) = v;
                    camera->pos.z              = v;
                    camera->dirty              = 1;
                }
            }
            break;
        case 8:
            if (camera->cam != 0) {
                lookAtTarget                = 0;
                *(s32 *) (frameBuf + 0x19c) = 0;
                *(s32 *) (frameBuf + 0x1a0) = 0;
                *(s32 *) (frameBuf + 0x1a4) = 0;
                v                           = -0x14cc;
                *(s32 *) (frameBuf + 0x1c)  = v;
                *(s32 *) (frameBuf + 0x48)  = v;
                *(s32 *) (frameBuf + 0x19c) = v;
                v                           = 0xb400;
                *(s32 *) (frameBuf + 0x20)  = v;
                *(s32 *) (frameBuf + 0x4c)  = v;
                *(s32 *) (frameBuf + 0x1a0) = v;
                v                           = -0x3800;
                *(s32 *) (frameBuf + 0x24)  = v;
                *(s32 *) (frameBuf + 0x50)  = v;
                *(s32 *) (frameBuf + 0x1a4) = v;
                cam                         = camera->cam;
                CamUpdate(cam);
                Mtx_TransformPoint44((frameBuf + 0x1a8), &cam->mtx, (frameBuf + 0x19c));
                cam                         = camera->cam;
                p                           = &cam->rot;
                v                           = p->x;
                *(s32 *) (frameBuf + 0x74)  = v;
                *(s32 *) (frameBuf + 0x1b4) = v;
                v                           = p->y;
                *(s32 *) (frameBuf + 0x78)  = v;
                *(s32 *) (frameBuf + 0x1b8) = v;
                v                           = p->z;
                *(s32 *) (frameBuf + 0x7c)  = v;
                *(s32 *) (frameBuf + 0x1bc) = v;
                a                           = 0;
                *(s32 *) (frameBuf + 0x2c)  = a;
                *(s32 *) (frameBuf + 0x80)  = a;
                k                           = 0x3243;
                r                           = _ll_sdiv((s64) a * 0x3243, 0xb4000);
                *(s32 *) (frameBuf + 0x28)  = r;
                *(s32 *) (frameBuf + 0x54)  = r;
                *(s32 *) (frameBuf + 0x1b4) = r;
                a                           = 0xb4000;
                *(s32 *) (frameBuf + 0x34)  = a;
                *(s32 *) (frameBuf + 0x84)  = a;
                k                           = 0x3243;
                r                           = _ll_sdiv((s64) a * 0x3243, 0xb4000);
                *(s32 *) (frameBuf + 0x30)  = r;
                *(s32 *) (frameBuf + 0x58)  = r;
                y                           = *(s32 *) (frameBuf + 0x1b8) + r;
                *(s32 *) (frameBuf + 0x1b8) = y;
                c                           = 0;
                b                           = c;
                v                           = camera->rot.x;
                *(s32 *) (frameBuf + 0x160) = v;
                if (*(s32 *) (frameBuf + 0x1b4) == v) {
                    v                           = camera->rot.y;
                    *(s32 *) (frameBuf + 0x164) = v;
                    if (y == v) {
                        b = 1;
                    }
                }
                if (b != 0) {
                    v                           = camera->rot.z;
                    *(s32 *) (frameBuf + 0x168) = v;
                    if (*(s32 *) (frameBuf + 0x1bc) == v) {
                        c = 1;
                    }
                }
                if (c == 0) {
                    v                           = *(s32 *) (frameBuf + 0x1b4);
                    *(s32 *) (frameBuf + 0x16c) = v;
                    camera->rot.x               = v;
                    v                           = *(s32 *) (frameBuf + 0x1b8);
                    *(s32 *) (frameBuf + 0x170) = v;
                    camera->rot.y               = v;
                    v                           = *(s32 *) (frameBuf + 0x1bc);
                    *(s32 *) (frameBuf + 0x174) = v;
                    camera->rot.z               = v;
                    camera->dirty               = 1;
                }
                v                          = camera->pos.x;
                *(s32 *) (frameBuf + 0xd8) = v;
                if (*(s32 *) (frameBuf + 0x1a8) != v) {
                    goto T8;
                }
                v                          = camera->pos.y;
                *(s32 *) (frameBuf + 0xdc) = v;
                if (*(s32 *) (frameBuf + 0x1ac) != v) {
                    goto T8;
                }
                v                          = camera->pos.z;
                *(s32 *) (frameBuf + 0xe0) = v;
                if (*(s32 *) (frameBuf + 0x1b0) == v) {
                    goto F8;
                }
            T8:
                changed = 1;
                goto J8;
            F8:
                changed = 0;
            J8:
                if (changed != 0) {
                    v                          = *(s32 *) (frameBuf + 0x1a8);
                    *(s32 *) (frameBuf + 0xe4) = v;
                    camera->pos.x              = v;
                    v                          = *(s32 *) (frameBuf + 0x1ac);
                    *(s32 *) (frameBuf + 0xe8) = v;
                    camera->pos.y              = v;
                    v                          = *(s32 *) (frameBuf + 0x1b0);
                    *(s32 *) (frameBuf + 0xec) = v;
                    camera->pos.z              = v;
                    camera->dirty              = 1;
                }
            }
            break;
        case 9:
            Camera_UpdateReturnToOrbit(camera);
            lookAtTarget = 0;
            break;
        case 6:
            Camera_UpdateLookTransition(camera);
            lookAtTarget = 0;
            break;
        case 7:
            pointIndex = camera->idx;
            if (pointIndex < camera->count) {
                u32 off;
                PathPt *point;
                s32 qx;
                s32 qy;
                s32 qz;
                off                         = pointIndex * 12;
                point                       = (PathPt *) ((u8 *) camera->path + off);
                qx                          = point->x << 12;
                *(s32 *) (frameBuf + 0x1c0) = qx;
                qy                          = point->y << 12;
                *(s32 *) (frameBuf + 0x1c4) = qy;
                qz                          = point->z << 12;
                *(s32 *) (frameBuf + 0x1c8) = qz;
                c                           = camera->pos.z;
                *(s32 *) (frameBuf + 0xf0)  = c;
                b                           = camera->pos.y;
                *(s32 *) (frameBuf + 0xf4)  = b;
                a                           = camera->pos.x;
                *(s32 *) (frameBuf + 0xf8)  = a;
                *(s32 *) (frameBuf + 0x1cc) = qx - a;
                *(s32 *) (frameBuf + 0x1d0) = qy - b;
                *(s32 *) (frameBuf + 0x1d4) = qz - c;
                Vec3_Length((frameBuf + 0x0), (frameBuf + 0x1cc));
                v                          = camera->speed;
                *(s32 *) (frameBuf + 0x5c) = v;
                if (*(s32 *) (frameBuf + 0x0) <= v) {
                    v                          = camera->pos.x;
                    *(s32 *) (frameBuf + 0xfc) = v;
                    if (*(s32 *) (frameBuf + 0x1c0) != v) {
                        goto T7a;
                    }
                    v                           = camera->pos.y;
                    *(s32 *) (frameBuf + 0x100) = v;
                    if (qy != v) {
                        goto T7a;
                    }
                    v                           = camera->pos.z;
                    *(s32 *) (frameBuf + 0x104) = v;
                    if (qz == v) {
                        goto F7a;
                    }
                T7a:
                    changed = 1;
                    goto J7a;
                F7a:
                    changed = 0;
                J7a:
                    if (changed != 0) {
                        v                           = *(s32 *) (frameBuf + 0x1c0);
                        *(s32 *) (frameBuf + 0x108) = v;
                        camera->pos.x               = v;
                        v                           = *(s32 *) (frameBuf + 0x1c4);
                        *(s32 *) (frameBuf + 0x10c) = v;
                        camera->pos.y               = v;
                        v                           = *(s32 *) (frameBuf + 0x1c8);
                        *(s32 *) (frameBuf + 0x110) = v;
                        camera->pos.z               = v;
                        camera->dirty               = 1;
                    }
                    camera->idx++;
                } else {
                    Vec3_Normalize((frameBuf + 0x1cc));
                    s                           = camera->speed;
                    *(s32 *) (frameBuf + 0x88)  = s;
                    x                           = (s32) (((s64) * (s32 *) (frameBuf + 0x1cc) * s + 0x800) >> 12);
                    *(s32 *) (frameBuf + 0x8c)  = x;
                    *(s32 *) (frameBuf + 0x114) = x;
                    *(s32 *) (frameBuf + 0x1cc) = x;
                    s                           = camera->speed;
                    *(s32 *) (frameBuf + 0x90)  = s;
                    y                           = (s32) (((s64) * (s32 *) (frameBuf + 0x1d0) * s + 0x800) >> 12);
                    *(s32 *) (frameBuf + 0x94)  = y;
                    *(s32 *) (frameBuf + 0x118) = y;
                    *(s32 *) (frameBuf + 0x1d0) = y;
                    s                           = camera->speed;
                    *(s32 *) (frameBuf + 0x98)  = s;
                    z                           = (s32) (((s64) * (s32 *) (frameBuf + 0x1d4) * s + 0x800) >> 12);
                    *(s32 *) (frameBuf + 0x9c)  = z;
                    *(s32 *) (frameBuf + 0x11c) = z;
                    *(s32 *) (frameBuf + 0x1d4) = z;
                    *(s32 *) (frameBuf + 0x178) = z;
                    *(s32 *) (frameBuf + 0x17c) = y;
                    *(s32 *) (frameBuf + 0x180) = x;
                    x                           = Add(camera->pos.x, x);
                    *(s32 *) (frameBuf + 0x1e4) = x;
                    y                           = Add(camera->pos.y, y);
                    *(s32 *) (frameBuf + 0x1e8) = y;
                    z                           = Add(camera->pos.z, z);
                    *(s32 *) (frameBuf + 0x1ec) = z;
                    changed                     = 0;
                    v                           = camera->pos.x;
                    *(s32 *) (frameBuf + 0x120) = v;
                    if (x != v) {
                        goto T7b;
                    }
                    v                           = camera->pos.y;
                    *(s32 *) (frameBuf + 0x124) = v;
                    if (y != v) {
                        goto T7b;
                    }
                    v                           = camera->pos.z;
                    *(s32 *) (frameBuf + 0x128) = v;
                    if (z == v) {
                        goto F7b;
                    }
                T7b:
                    changed = 1;
                F7b:
                    if (changed != 0) {
                        camera->pos.x               = *(s32 *) (frameBuf + 0x1e4);
                        v                           = *(s32 *) (frameBuf + 0x1e8);
                        *(s32 *) (frameBuf + 0x12c) = v;
                        camera->pos.y               = v;
                        v                           = *(s32 *) (frameBuf + 0x1ec);
                        *(s32 *) (frameBuf + 0x130) = v;
                        camera->pos.z               = v;
                        camera->dirty               = 1;
                    }
                }
            } else if (camera->loop != 0) {
                lastPoint                   = &camera->path[pointIndex - 1];
                x                           = lastPoint->x << 12;
                *(s32 *) (frameBuf + 0x1f0) = x;
                y                           = lastPoint->y << 12;
                *(s32 *) (frameBuf + 0x1f4) = y;
                z                           = lastPoint->z << 12;
                *(s32 *) (frameBuf + 0x1f8) = z;
                v                           = camera->pos.x;
                *(s32 *) (frameBuf + 0x134) = v;
                if (x != v) {
                    goto T7c;
                }
                v                           = camera->pos.y;
                *(s32 *) (frameBuf + 0x138) = v;
                if (y != v) {
                    goto T7c;
                }
                v                           = camera->pos.z;
                *(s32 *) (frameBuf + 0x13c) = v;
                if (z == v) {
                    goto F7c;
                }
            T7c:
                changed = 1;
                goto J7c;
            F7c:
                changed = 0;
            J7c:
                if (changed != 0) {
                    camera->pos.x               = *(s32 *) (frameBuf + 0x1f0);
                    v                           = *(s32 *) (frameBuf + 0x1f4);
                    *(s32 *) (frameBuf + 0x140) = v;
                    camera->pos.y               = v;
                    v                           = *(s32 *) (frameBuf + 0x1f8);
                    *(s32 *) (frameBuf + 0x144) = v;
                    camera->pos.z               = v;
                    camera->dirty               = 1;
                }
            }
            if (camera->target != 0) {
                p                          = camera->target;
                v                          = p->x;
                *(s32 *) (frameBuf + 0xa0) = v;
                camera->look.x             = v;
                v                          = p->y;
                *(s32 *) (frameBuf + 0xa4) = v;
                camera->look.y             = v;
                v                          = p->z;
                *(s32 *) (frameBuf + 0xa8) = v;
                camera->look.z             = v;
                lookAtTarget               = 0;
                v                          = camera->ofs.x;
                *(s32 *) (frameBuf + 0xac) = v;
                camera->look.x += v;
                v                          = camera->ofs.y;
                *(s32 *) (frameBuf + 0xb0) = v;
                camera->look.y += v;
                v                          = camera->ofs.z;
                *(s32 *) (frameBuf + 0xb4) = v;
                camera->look.z += v;
                Camera_LookAt(camera, &camera->look);
            }
            break;
    }
    if (camera->target != 0 && lookAtTarget != 0) {
        p                          = camera->target;
        v                          = p->x;
        *(s32 *) (frameBuf + 0xb8) = v;
        camera->look.x             = v;
        v                          = p->y;
        *(s32 *) (frameBuf + 0xbc) = v;
        camera->look.y             = v;
        v                          = p->z;
        *(s32 *) (frameBuf + 0xc0) = v;
        camera->look.z             = v;
        Camera_LookAt(camera, &camera->look);
    }
    Camera_UpdateShake(camera);
    Camera_SyncView(camera);
    View3D_Copy(gRenderer, camera->f88);
}
