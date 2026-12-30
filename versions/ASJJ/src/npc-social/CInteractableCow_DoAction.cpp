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

struct Handler;

struct Sim {
    u8 pad0[0xa];
    u16 id;
    u16 type;
    u8 pade[0x78 - 0xe];
    Vec3 pos;
    u8 pad84[0x128 - 0x84];
    u8 events[8];
    Handler *handler;
};

struct Handler {
    void *vt;
    Sim *obj;
    s32 n;
    s32 cur;
    u8 buf[13];
    u8 f1d;
    u8 f1e;

    void Clear() {
        n   = 0;
        cur = 0;
    }
    void Insert(u8 action) {
        for (s32 i = n; i > cur; i--) {
            buf[i] = buf[(u32) (i - 1)];
        }
        buf[cur] = action;
        cur++;
        n++;
    }
};

struct World {
    u8 pad[0xf8];
    Sim *sim;
};

struct Game {
    u8 pad0[0x18];
    u8 log[0x2164 - 0x18];
    s32 count;
};

struct SimNode {
    Sim *sim;
    SimNode *next;
};

struct SimList {
    u8 pad[0x34];
};

struct MsgAnim {
    u8 base[0x10];
    s32 f10;
    u8 pad14[0x30 - 0x14];
    u16 anim;
    u8 rest[0x3c - 0x32];
};

struct MsgTalk {
    u8 base[0x10];
    u16 f10;
    u16 kind;
    u8 rest[0x28 - 0x14];
};

struct MsgFace {
    u8 base[0x10];
    Vec3 pos;
    u8 rest[0x30 - 0x1c];
};

extern "C" {
extern Game *gState;
extern World *gWorld;
extern s32 gGame;
extern s32 gScreen;
extern SimList gActorLists[];

s32 IInteractable_DoAction(Handler *, s32);
void Pocket_AddItem(void *, s32);
s32 Pocket_FindItem(void *, u32);
void IInteractable_RemoveAction(Handler *, s32);
void CAnimationControllerParams_Ctor(MsgAnim *);
void CSFXControllerParams_Ctor(MsgTalk *);
void CGradualLookAtControllerParams_Ctor(MsgFace *);
void Actor_PushController(Sim *, s32, void *, s32);
void ControllerParams_Dtor(void *);
void Game_OpenMenu(s32, s32, s32, Sim *, s32, s32);
void CControllerManager_SendMessage(void *, s32, Sim *, s32);
void State_SetFlag(Game *, s32, s32);
void Sound_PlayAt(s32, Vec3 *);
SimNode *CListManager_GetHead(SimList *);

/* Cow: 0x5A milking gives a milk (0x145 to 0x148 depending on +0x1D tip and +0x1E), 0x59 tip (message 0x4A), 5
 * gift, 0x1D takes the mystic bell (item 0x4D). */
s32 CInteractableCow_DoAction(Handler *menu, s32 actionIndex) {
    switch (menu->buf[actionIndex]) {
        case 3:
            return IInteractable_DoAction(menu, actionIndex);
        case 0x5a:
            if (gState->count < 6) {
                if (menu->f1d == 0) {
                    if (menu->f1e == 0) {
                        Pocket_AddItem(gState->log, 0x145);
                    } else {
                        Pocket_AddItem(gState->log, 0x147);
                    }
                } else {
                    if (menu->f1e == 0) {
                        Pocket_AddItem(gState->log, 0x146);
                    } else {
                        Pocket_AddItem(gState->log, 0x148);
                    }
                }
                IInteractable_RemoveAction(menu, 0x5a);
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                MsgAnim animParams;
                MsgTalk sfxParams;
                MsgFace lookParams;
                CAnimationControllerParams_Ctor(&animParams);
                CSFXControllerParams_Ctor(&sfxParams);
                sfxParams.kind  = 0x266;
                animParams.f10  = 0x47;
                animParams.anim = 0x15;
                Actor_PushController(gWorld->sim, 0x2d, &sfxParams, 0);
                Actor_PushController(gWorld->sim, 3, &animParams, 0);
                CGradualLookAtControllerParams_Ctor(&lookParams);
                lookParams.pos = menu->obj->pos;
                Actor_PushController(gWorld->sim, 0x10, &lookParams, 0);
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                ControllerParams_Dtor(&lookParams);
                ControllerParams_Dtor(&sfxParams);
                ControllerParams_Dtor(&animParams);
            }
            return 4;
        case 5:
            Game_OpenMenu(gGame, 0xd, 1, menu->obj, 0, 0);
            return 0;
        case 0x59:
            menu->f1d = 1;
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            CControllerManager_SendMessage(menu->obj->events, 0x4a, gWorld->sim, 2);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            return 6;
        case 0x1d:
            if (gState->count < 6 && Pocket_FindItem(gState->log, 0x4d) == 6) {
                Pocket_AddItem(gState->log, 0x4d);
                State_SetFlag(gState, 0x25, 0);
                IInteractable_RemoveAction(menu, 0x1d);
                Sound_PlayAt(0x47, &menu->obj->pos);
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                for (SimNode *node = CListManager_GetHead(&gActorLists[gScreen]); node != 0; node = node->next) {
                    Sim *other = node->sim;
                    if (other->type == 2 && other->id == 0x35) {
                        other->handler->Clear();
                        other->handler->Insert(5);
                    }
                }
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
            } else {
                IInteractable_RemoveAction(menu, 0x1d);
            }
            return 4;
        default:
            return 0;
    }
}
}
