/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

extern "C" {

void CController_Ctor(void *, void *, void *);
void ControllerParams_Ctor(void *);
void ControllerParams_SetType(void *, s32);
void Actor_AddController(void *, s32, void *, void *);
void Actor_PushController(void *, s32, void *, void *);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);
void CFlameControllerParams_Ctor(void *);
void CCowControllerParams_Ctor(void *);
void CGhostControllerParams_Ctor(void *);
void CIdleControllerParams_Ctor(void *);
void CNotGoonCommanderControllerParams_Ctor(void *);
void CShopkeeperControllerParams_Ctor(void *);
void CGoonControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void CGuisseppiControllerParams_Ctor(void *);
s32 Hotel_IsStatueOfferingActive(void *);
s32 State_GetFlag(void *, s32);
s32 Npc_GetVoiceSound(void *, s32);
void *Mem_New(s32, s32, s32);
void *CActorObject_CtorFromId(void *, s32);
extern u32 CNPCController_vtable;
extern u8 *gState;
extern GameWorld *gWorld;

typedef struct {
    void (*f0)(void);
    void (*f4)(void);
    void (*f8)(void);
    void (*fc)(void *, s32);
} Vt;

typedef struct {
    Vt *vt;
    u8 *unk_4;
    u8 unk_8[8];
    s16 unk_10;
    u8 unk_12[6];
    u8 m[0x10];
    u8 unk_28;
    u8 unk_29[3];
    s32 unk_2c;
    s32 unk_30;
    u8 unk_34;
} Obj;

typedef struct {
    u8 unk_0[0x10];
    u8 unk_10;
    u8 unk_11[7];
    s32 unk_18;
} Msg1c;

typedef struct {
    u8 unk_0[0x1c];
    s16 unk_1c;
    u8 unk_1e[0x12];
    s16 unk_30;
    u8 unk_32[0xa];
    s32 unk_3c;
    u8 unk_40[0xc];
} Msg40;

/* Constructor of the general NPC controller (type 5): depending on the id, adds cow, ghost, enemy, shopkeeper,
 * Xizzle or CGuisseppiController by default. */
void *CNPCController_Ctor(Obj *self, u8 *owner) {
    u8 *m;

    CController_Ctor(self, owner, self->m);
    m        = self->m;
    self->vt = (Vt *) &CNPCController_vtable;
    ControllerParams_Ctor(m);
    ControllerParams_SetType(m, 5);
    ((Msg1c *) m)->unk_10                           = 1;
    ((Msg1c *) m)->unk_18                           = 9;
    ((CWaitForControllerParams *) m)->actorToRemove = ((Msg1c *) m)->unk_18;
    self->unk_10                                    = 5;
    ((VA *) self)->f3(*(s32 *) (owner + 4));
    switch (*(u16 *) (self->unk_4 + 0xa)) {
        case 0: {
            u32 s[4];
            CFlameControllerParams_Ctor(s);
            Actor_AddController(self->unk_4, 0x1c, s, self);
            ControllerParams_Dtor(s);
            break;
        }
        case 53:
        case 54: {
            u32 s[7];
            CCowControllerParams_Ctor(s);
            Actor_AddController(self->unk_4, 0x2a, s, self);
            ControllerParams_Dtor(s);
            break;
        }
        case 55: {
            u32 s[7];
            CGhostControllerParams_Ctor(s);
            Actor_AddController(self->unk_4, 0x2b, s, self);
            ControllerParams_Dtor(s);
            break;
        }
        case 42:
        case 43: {
            Msg1c s;
            CIdleControllerParams_Ctor(&s);
            s.unk_18 = 4;
            s.unk_10 = 0;
            Actor_PlayAnim(self->unk_4, 0, 0, 1, 0);
            Actor_PushController(self->unk_4, 1, &s, self);
            ControllerParams_Dtor(&s);
            break;
        }
        case 56: {
            u32 s[7];
            CNotGoonCommanderControllerParams_Ctor(s);
            Actor_AddController(self->unk_4, 0x4b, s, self);
            ControllerParams_Dtor(s);
            break;
        }
        case 41:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 51:
        case 52: {
            u32 s[4];
            CShopkeeperControllerParams_Ctor(s);
            Actor_AddController(self->unk_4, 0x1d, s, self);
            ControllerParams_Dtor(s);
            break;
        }
        case 1:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40: {
            u32 s[4];
            CGoonControllerParams_Ctor(s);
            Actor_AddController(self->unk_4, 0x2f, s, self);
            ControllerParams_Dtor(s);
            break;
        }
        case 13: {
            u32 s[7];
            if (Hotel_IsStatueOfferingActive(((GameState *) gState)->hotel) == 0 && State_GetFlag(gState, 0x26) != 0) {
                Msg40 m;
                CWaitForControllerParams_Ctor(&m);
                m.unk_30 = 0xb3;
                m.unk_1c = 0;
                m.unk_3c = Npc_GetVoiceSound(gState + 0x21e4 + *(u16 *) (self->unk_4 + 0xa) * 0x2c, 10);
                Actor_AddController(self->unk_4, 8, &m, self);
                ControllerParams_Dtor(&m);
            } else {
                CGuisseppiControllerParams_Ctor(s);
                Actor_AddController(self->unk_4, 0xc, s, self);
                ControllerParams_Dtor(s);
            }
            break;
        }
        case 23: {
            s32 roomNumber = gWorld->roomId;
            if (roomNumber >= 0x16 && roomNumber <= 0x17) {
                void *prop = Mem_New(0x214, 0, 4);
                if (prop != 0) {
                    prop = CActorObject_CtorFromId(prop, 0x11f);
                }
                *(void **) (self->unk_4 + 0x1c) = prop;
                Actor_PlayAnim(self->unk_4, 0xc4, 1, 1, 0);
                break;
            }
        }
        default: {
            u32 s[7];
            CGuisseppiControllerParams_Ctor(s);
            Actor_AddController(self->unk_4, 0xc, s, self);
            ControllerParams_Dtor(s);
            break;
        }
    }
    self->unk_34 = 0;
    return self;
}
}
