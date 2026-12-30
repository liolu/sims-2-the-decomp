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
};

struct Sim {
    u8 pad0[0x78];
    Vec3 pos;
    u8 pad84[0xe0 - 0x84];
    u8 queue[0x128 - 0xe0];
    u8 events[4];
};

struct World {
    u8 pad[0xf8];
    Sim *sim;
};

struct Spot {
    u8 pad[4];
    Vec3 pos;
};

struct Handler {
    void *vt;
    Sim *obj;
    s32 n;
    s32 cur;
    u8 buf[1];
};

struct MsgAnim {
    u8 base[0x20];
    Sim *target;
    u8 pad24[0x30 - 0x24];
    u16 anim;
    u8 b32;
    u8 b33;
    u8 rest[0x3c - 0x34];
};

struct MsgStop {
    u8 base[0x10];
    s32 f10;
    u8 rest[0x1c - 0x14];
};

struct MsgFace {
    u8 base[0x10];
    Vec3 pos;
    u16 mode;
    u8 rest[0x30 - 0x1e];
};

struct MsgMove {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[8];
    Fx32 speed;
    u8 rest[0x34 - 0x28];
};

struct MsgWait {
    u8 base[0x1c];
    u16 time;
    Fx32 speed;
    u8 pad24[8];
    s32 f2c;
    u16 anim;
    u8 pad32[6];
    u8 b38;
    u8 rest[0x48 - 0x39];
};

extern "C" {
extern World *gWorld;
extern s32 gScreen;

void CAnimationControllerParams_Ctor(MsgAnim *);
void CCoreStateControllerParams_Ctor(MsgStop *);
void CGradualLookAtControllerParams_Ctor(MsgFace *);
void CWaitForControllerParams_Ctor(MsgWait *);
void CWaypointControllerParams_Ctor(MsgMove *);
void IInteractable_SaveActions(Handler *);
void IInteractable_RestoreActions(Handler *);
void IInteractable_RefreshHud(Handler *);
void State_SetInputLock(Sim *, s32, s32);
void Actor_PushController(Sim *, s32, void *, s32);
Spot *Actor_FindNearestUsePoint(Sim *, Vec3 *);
void ControllerParams_Dtor(void *);
s32 CControllerManager_IsControllerActive(void *, s32, s32);
void CControllerManager_SendMessage(void *, s32, s32, s32);

/* Freezer meat: 0x1B "Punch" places the player in front of it in punching position; 0x0C stops and restores the
 * actions. */
s32 CInteractableFreezerMeat_DoAction(Handler *interactable, s32 actionIndex) {
    switch (interactable->buf[actionIndex]) {
        case 0x1b: {
            Sim *sim = gWorld->sim;
            MsgAnim anim;
            MsgStop stop;
            MsgFace face;
            MsgMove move;
            MsgWait wait;
            s32 i;

            CAnimationControllerParams_Ctor(&anim);
            CCoreStateControllerParams_Ctor(&stop);
            CGradualLookAtControllerParams_Ctor(&face);
            CWaitForControllerParams_Ctor(&wait);
            CWaypointControllerParams_Ctor(&move);
            IInteractable_SaveActions(interactable);
            for (i = interactable->n; i > interactable->cur; i--) {
                interactable->buf[i] = interactable->buf[(u32) (i - 1)];
            }
            interactable->buf[interactable->cur] = 0xc;
            interactable->cur++;
            interactable->n++;
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            State_SetInputLock(sim, 0, 0);
            stop.f10 = 0;
            Actor_PushController(sim, 0x26, &stop, 0);
            anim.target = interactable->obj;
            anim.b33    = 1;
            anim.anim   = 0;
            Actor_PushController(sim, 3, &anim, 0);
            wait.anim  = 0x70;
            wait.time  = 0x1fe;
            wait.f2c   = 0;
            wait.speed = Fx32(0x800);
            wait.b38   = 1;
            Actor_PushController(sim, 8, &wait, 0);
            anim.target = interactable->obj;
            anim.anim   = 0x29;
            anim.b33    = 1;
            Actor_PushController(sim, 3, &anim, 0);
            anim.anim   = 0x6f;
            anim.target = 0;
            anim.b33    = 0;
            Actor_PushController(sim, 3, &anim, 0);
            face.pos  = interactable->obj->pos;
            face.mode = 7;
            Actor_PushController(sim, 0x10, &face, 0);
            move.pos   = Actor_FindNearestUsePoint(interactable->obj, &sim->pos)->pos;
            move.speed = Fx32(0x1000);
            Actor_PushController(sim, 0x1b, &move, 0);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            ControllerParams_Dtor(&move);
            ControllerParams_Dtor(&wait);
            ControllerParams_Dtor(&face);
            ControllerParams_Dtor(&stop);
            ControllerParams_Dtor(&anim);
            return 5;
        }
        case 0xc:
            if (CControllerManager_IsControllerActive(gWorld->sim->queue, 8, 0) == 0) {
                return 0;
            }
            IInteractable_RestoreActions(interactable);
            CControllerManager_SendMessage(gWorld->sim->events, 2, 0, 2);
            IInteractable_RefreshHud(interactable);
            return 6;
        default:
            return 0;
    }
}
}
