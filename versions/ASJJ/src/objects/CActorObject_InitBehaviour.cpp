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
    void Set(Fx32 ax, Fx32 ay, Fx32 az) {
        x.v = ax.v;
        y.v = ay.v;
        z.v = az.v;
    }
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        Set(ax, ay, az);
    }
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Obj;
struct Comp;

/* sprite resource holder */
struct Sprite {
    void *a;
    u8 *res;
    u8 pad8[8];
};

struct Track {
    u8 pad0[0x14];
    u8 f14;
    u8 f15;
    u8 f16;
    u8 f17;
    Fx32 speed;
};

struct Player {
    u8 pad0[0x10];
};

struct Book {
    u8 pad[0xc];
};

struct Game {
    u32 flags;
    u8 pad4[0x18 - 4];
    Book book;
    u8 pad1c[0x41ec - 0x1c];
    u16 f41ec;
    u8 pad41ee[0x44bd - 0x41ee];
    u8 f44bd;
    u8 pad44be[0x4800 - 0x44be];
    s32 f4800;
};

struct Pose {
    s16 h[9];
};

extern "C" {
extern Game *gState;
extern u8 IInteractable_vtable[];
extern u8 CInteractableTakeable_vtable[];
extern u8 IPocketable_vtable[];
extern u8 CInteractableTestPickup_vtable[];
extern u8 data_0212f88c[];
extern u16 data_02117a2c[];
extern u16 data_02117940[];
extern u16 data_021179a0[];
extern u16 data_02117980[];
extern u16 data_02117934[];
extern u16 data_02117954[];
extern u16 data_02117968[];
extern u16 data_021179cc[];
extern u16 data_021179fc[];

void ControllerParams_Dtor(void *);
void TexImage_Ctor(void *, s32);
void TexImage_Dtor(void *);
void TexImage_LoadRawWithPalette(void *, u32, s32, s32, s32);
void TexImage_SetPaletteSize(void *, s32);
void ModelRes_SetImage(void *, void *);
void ModelRes_LoadPaletteData(void *, s32, s32, s32, s32, s32);
s32 RomBin_Get(s32);
void *Mem_New(s32, s32, s32);
Pose *ObjectDef_GetObject(s32);
s32 Random_GetRange(s32, s32);
s32 State_GetFlag(Game *, s32);
s32 Player_GetRoomPlateIndex(Book *);
s32 Player_IsPlateReady(Book *);
void CInteractableBrochureRack_SetStockTexture(Comp *, s32);
void CObjBgCollision_AddShape(Player *, s32, s32);
Track *CObjBgCollision_GetMainShape(Player *);
s32 Sound_PlayAt(s32, const Vec3 *);
void NNSi_G3dModifyPolygonAttrMask(u8 *, s32, s32);
void CModelAnimActor_EnableControllers(Obj *, s32);
void *Actor_AddController(Obj *, s32, void *, void *);
void Actor_PlayAnim(Obj *, s32, s32, s32, s32);
void CPocketableObjectControllerParams_Ctor(void *);
void CTrashControllerParams_Ctor(void *);
void CMusicKeyboardControllerParams_Ctor(void *);
void CArtGalleryPaintingControllerParams_Ctor(void *);
void CDecorativeControllerParams_Ctor(void *);
void CChairControllerParams_Ctor(void *);
void CSinkControllerParams_Ctor(void *);
void CCowthuluControllerParams_Ctor(void *);
void CYetiStatueControllerParams_Ctor(void *);
void CStatPanelControllerParams_Ctor(void *);
void CFridgeControllerParams_Ctor(void *);
void CDresserControllerParams_Ctor(void *);
void CTVControllerParams_Ctor(void *);
void CBunyipControllerParams_Ctor(void *);
void CShowerControllerParams_Ctor(void *);
void CArcadeControllerParams_Ctor(void *);
void CBubblerControllerParams_Ctor(void *);
void CMoneyMachineControllerParams_Ctor(void *);
void CTreadmillControllerParams_Ctor(void *);
void CModBedControllerParams_Ctor(void *);
void CSkyDiveControllerParams_Ctor(void *);
void CLotteryTicketControllerParams_Ctor(void *);
void CSlotMachineControllerParams_Ctor(void *);
void CZoltronControllerParams_Ctor(void *);
void CFlameControllerParams_Ctor(void *);
void CTumbleweedControllerParams_Ctor(void *);
void CRandomWalkControllerParams_Ctor(void *);
Comp *CInteractableCountable_Ctor(Comp *, Obj *, s32);
Comp *CInteractableAlienAutopsy_Ctor(Comp *, Obj *);
Comp *CInteractableArcade_Ctor(Comp *, Obj *, s32);
Comp *CInteractableBed_Ctor(Comp *, Obj *, s32);
Comp *CInteractableBills_Ctor(Comp *, Obj *);
Comp *CInteractableBlueprints_Ctor(Comp *, Obj *);
Comp *CInteractableBrandingIron_Ctor(Comp *, Obj *);
Comp *CInteractableBrochureRack_Ctor(Comp *, Obj *);
Comp *CInteractableBunyip_Ctor(Comp *, Obj *, s32);
Comp *CInteractableBubbler_Ctor(Comp *, Obj *, s32);
Comp *CInteractableCellphone_Ctor(Comp *, Obj *, s32);
Comp *CInteractableComputer_Ctor(Comp *, Obj *);
Comp *CInteractableCowthulu_Ctor(Comp *, Obj *);
Comp *CInteractableDanceMachine_Ctor(Comp *, Obj *, s32);
Comp *CInteractableDanishDresser_Ctor(Comp *, Obj *, s32);
Comp *CInteractableDecorative_Ctor(Comp *, Obj *, s32, s32);
Comp *CInteractableEgyptStatue_Ctor(Comp *, Obj *);
Comp *CInteractableElevator_Ctor(Comp *, Obj *);
Comp *CInteractableFreezerMeat_Ctor(Comp *, Obj *);
Comp *CInteractableFridge_Ctor(Comp *, Obj *, s32);
Comp *CInteractableFurnace_Ctor(Comp *, Obj *);
Comp *CInteractableIck_Ctor(Comp *, Obj *);
Comp *CInteractableLottery_Ctor(Comp *, Obj *);
Comp *CInteractablePainting_Ctor(Comp *, Obj *, s32);
Comp *CInteractableCouch_Ctor(Comp *, Obj *, s32);
Comp *CInteractableLawnChair_Ctor(Comp *, Obj *);
Comp *CInteractableModBed_Ctor(Comp *, Obj *, s32);
Comp *CInteractableMoogooMonkey_Ctor(Comp *, Obj *);
Comp *CInteractableMoneyMachine_Ctor(Comp *, Obj *, s32);
Comp *CInteractableMusicKeyboard_Ctor(Comp *, Obj *);
Comp *CInteractablePileOfMoney_Ctor(Comp *, Obj *);
Comp *CInteractablePirateGame_Ctor(Comp *, Obj *);
Comp *CInteractablePyramid_Ctor(Comp *, Obj *);
Comp *CInteractableRatsuit_Ctor(Comp *, Obj *);
Comp *CInteractableSarco_Ctor(Comp *, Obj *, s32);
Comp *CInteractableSink_Ctor(Comp *, Obj *, s32);
Comp *CInteractableShower_Ctor(Comp *, Obj *, s32);
Comp *CInteractableSkillpoint_Ctor(Comp *, Obj *);
Comp *CInteractableSkyDive_Ctor(Comp *, Obj *);
Comp *CInteractableSlotMachine_Ctor(Comp *, Obj *, s32);
Comp *CInteractableStatPanel_Ctor(Comp *, Obj *);
Comp *CInteractableToilet_Ctor(Comp *, Obj *, s32);
Comp *CInteractableTrash_Ctor(Comp *, Obj *, s32);
Comp *CInteractableTreadmill_Ctor(Comp *, Obj *, s32);
Comp *CInteractableTV_Ctor(Comp *, Obj *, s32);
Comp *CInteractableVacuum_Ctor(Comp *, Obj *);
Comp *CInteractableXamStereo_Ctor(Comp *, Obj *, s32);
Comp *CInteractableZoltron_Ctor(Comp *, Obj *, s32);
}

struct Comp {
    u8 *vt;
    Obj *obj;
    s32 n;
    s32 cur;
    u8 buf[4];
    s32 f14;
    u8 pad18[4];
    u8 f1c;
    u8 pad1d[3];

    void Put(const s32 &i, u8 v) {
        buf[i] = v;
    }
    void Push(u8 v) {
        s32 i;
        for (i = n; i > cur; i--) {
            buf[i] = buf[(u32) (i - 1)];
        }
        Put(cur, v);
        cur++;
        n++;
    }
};

struct Comp3 : Comp {
    u8 *vt2;
    s32 kind;
    s32 pose;
    u8 f2c;
    u8 f2d;

    void InitBase(Obj *o) {
        vt  = IInteractable_vtable;
        obj = o;
        n   = 0;
        cur = 0;
        f14 = 0;
        f1c = 1;
    }
    void InitPose(s32 k) {
        vt2  = IPocketable_vtable;
        kind = k;
        pose = ObjectDef_GetObject(k)->h[7];
        f2c  = 1;
        f2d  = 0;
    }
    void Init(Obj *o) {
        InitBase(o);
        vt = CInteractableTakeable_vtable;
        Push(1);
        InitPose(3);
        vt  = CInteractableTestPickup_vtable;
        vt2 = data_0212f88c;
    }
};

struct Tex {
    u8 body[0x24];
    Tex(s32 k) {
        TexImage_Ctor(this, k);
    }
    ~Tex() {
        TexImage_Dtor(this);
    }
};

/* common part of the messages; MsgN is the one sent with type N */
struct MsgHead {
    s16 f0;
    s8 f2;
    s32 f4;
    s32 f8;
    s32 type;
};

struct Msg21 {
    MsgHead head;
    s32 kind;
    Msg21() {
        CPocketableObjectControllerParams_Ctor(this);
    }
    ~Msg21() {
        ControllerParams_Dtor(this);
    }
};

struct Msg40 {
    MsgHead head;
    Msg40() {
        CTrashControllerParams_Ctor(this);
    }
    ~Msg40() {
        ControllerParams_Dtor(this);
    }
};

struct Msg22 {
    MsgHead head;
    Msg22() {
        CMusicKeyboardControllerParams_Ctor(this);
    }
    ~Msg22() {
        ControllerParams_Dtor(this);
    }
};

struct Msg15 {
    MsgHead head;
    s32 kind;
    Msg15() {
        CArtGalleryPaintingControllerParams_Ctor(this);
    }
    ~Msg15() {
        ControllerParams_Dtor(this);
    }
};

struct Msg26 {
    MsgHead head;
    Msg26() {
        CDecorativeControllerParams_Ctor(this);
    }
    ~Msg26() {
        ControllerParams_Dtor(this);
    }
};

struct Msg14 {
    MsgHead head;
    Msg14() {
        CChairControllerParams_Ctor(this);
    }
    ~Msg14() {
        ControllerParams_Dtor(this);
    }
};

struct Msg36 {
    MsgHead head;
    Msg36() {
        CSinkControllerParams_Ctor(this);
    }
    ~Msg36() {
        ControllerParams_Dtor(this);
    }
};

struct Msg60 {
    MsgHead head;
    Msg60() {
        CCowthuluControllerParams_Ctor(this);
    }
    ~Msg60() {
        ControllerParams_Dtor(this);
    }
};

struct Msg72 {
    MsgHead head;
    Msg72() {
        CYetiStatueControllerParams_Ctor(this);
    }
    ~Msg72() {
        ControllerParams_Dtor(this);
    }
};

struct Msg59 {
    MsgHead head;
    s32 kind;
    Msg59() {
        CStatPanelControllerParams_Ctor(this);
    }
    ~Msg59() {
        ControllerParams_Dtor(this);
    }
};

struct Msg31 {
    MsgHead head;
    Msg31() {
        CFridgeControllerParams_Ctor(this);
    }
    ~Msg31() {
        ControllerParams_Dtor(this);
    }
};

struct Msg25 {
    MsgHead head;
    Msg25() {
        CDresserControllerParams_Ctor(this);
    }
    ~Msg25() {
        ControllerParams_Dtor(this);
    }
};

struct Msg64 {
    MsgHead head;
    Msg64() {
        CTVControllerParams_Ctor(this);
    }
    ~Msg64() {
        ControllerParams_Dtor(this);
    }
};

struct Msg57 {
    MsgHead head;
    Msg57() {
        CBunyipControllerParams_Ctor(this);
    }
    ~Msg57() {
        ControllerParams_Dtor(this);
    }
};

struct Msg37 {
    MsgHead head;
    Msg37() {
        CShowerControllerParams_Ctor(this);
    }
    ~Msg37() {
        ControllerParams_Dtor(this);
    }
};

struct Msg49 {
    MsgHead head;
    u8 kind;
    Msg49() {
        CArcadeControllerParams_Ctor(this);
    }
    ~Msg49() {
        ControllerParams_Dtor(this);
    }
};

struct Msg58 {
    MsgHead head;
    Msg58() {
        CBubblerControllerParams_Ctor(this);
    }
    ~Msg58() {
        ControllerParams_Dtor(this);
    }
};

struct Msg67 {
    MsgHead head;
    Msg67() {
        CMoneyMachineControllerParams_Ctor(this);
    }
    ~Msg67() {
        ControllerParams_Dtor(this);
    }
};

struct Msg65 {
    MsgHead head;
    Msg65() {
        CTreadmillControllerParams_Ctor(this);
    }
    ~Msg65() {
        ControllerParams_Dtor(this);
    }
};

struct Msg46 {
    MsgHead head;
    Msg46() {
        CModBedControllerParams_Ctor(this);
    }
    ~Msg46() {
        ControllerParams_Dtor(this);
    }
};

struct Msg53 {
    MsgHead head;
    Msg53() {
        CSkyDiveControllerParams_Ctor(this);
    }
    ~Msg53() {
        ControllerParams_Dtor(this);
    }
};

struct Msg68 {
    MsgHead head;
    Msg68() {
        CLotteryTicketControllerParams_Ctor(this);
    }
    ~Msg68() {
        ControllerParams_Dtor(this);
    }
};

struct Msg44 {
    MsgHead head;
    Msg44() {
        CSlotMachineControllerParams_Ctor(this);
    }
    ~Msg44() {
        ControllerParams_Dtor(this);
    }
};

struct Msg56 {
    MsgHead head;
    Msg56() {
        CZoltronControllerParams_Ctor(this);
    }
    ~Msg56() {
        ControllerParams_Dtor(this);
    }
};

struct Msg28 {
    MsgHead head;
    Msg28() {
        CFlameControllerParams_Ctor(this);
    }
    ~Msg28() {
        ControllerParams_Dtor(this);
    }
};

struct Msg66 {
    MsgHead head;
    Msg66() {
        CTumbleweedControllerParams_Ctor(this);
    }
    ~Msg66() {
        ControllerParams_Dtor(this);
    }
};

struct Msg10 {
    MsgHead head;
    u8 body[0x18];
    Msg10() {
        CRandomWalkControllerParams_Ctor(this);
    }
    ~Msg10() {
        ControllerParams_Dtor(this);
    }
};

struct Obj {
    void *vt;
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x24 - 0xc];
    Player player;
    u8 pad34[0x78 - 0x34];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    u8 pad9c[0xdc - 0x9c];
    u8 dirty;
    u8 paddd[0x130 - 0xdd];
    Comp *comp;
    u8 pad134[0x144 - 0x134];
    s32 sound;
    u8 pad148[0x14d - 0x148];
    u8 f14d;
    u8 pad14e[0x1a4 - 0x14e];
    Sprite sprite;

    void ApplyScale(const Vec3 &s) {
        if (s != scale) {
            scale.Copy(s);
            dirty = 1;
        }
    }
    void SetScale(const Vec3 &s) {
        ApplyScale(s);
    }
    void SetScale(Fx32 x, Fx32 y, Fx32 z) {
        SetScale(Vec3(x, y, z));
    }
};

static inline u8 *GetModel(u8 *res) {
    u8 *t = res;
    return t + *(s32 *) (t + *(u16 *) (t + 0xe) + 0xc);
}

/* Creates the behaviour object of an actor and sends the messages it starts with, according to its id.
   isNew is 0 when only the page of the object changed (CActorObject_SetDirtyVariant): some messages are then skipped. */

/* Big switch on the object id: creates its controllers and the CInteractable class that defines what the player
 * can do with it. isNew is 0 when only the page of the object changed, and some controllers are then skipped. */
extern "C" void CActorObject_InitBehaviour(Obj *self, s32 isNew) {
    switch (self->id) {
        case 0x3: {
            Msg21 params;
            params.kind = self->id;
            Actor_AddController(self, 21, &params, 0);
            Comp3 *usable = (Comp3 *) Mem_New(0x30, 0, 4);
            if (usable != 0) {
                usable->Init(self);
            }
            self->comp = usable;
            break;
        }
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xa:
        case 0xb: {
            Msg40 params;
            Actor_AddController(self, 40, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableTrash_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xc: {
            if (gState->f41ec != 0) {
                Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
                if (usable != 0) {
                    usable = CInteractableBills_Ctor(usable, self);
                }
                self->comp = usable;
            } else {
                self->flags &= ~1;
            }
            break;
        }
        case 0x1b: {
            CModelAnimActor_EnableControllers(self, 0);
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableAlienAutopsy_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0x1c: {
            Msg22 params;
            Actor_AddController(self, 22, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableMusicKeyboard_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0x1d: {
            CModelAnimActor_EnableControllers(self, 0);
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractablePirateGame_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0x1e: {
            if (State_GetFlag(gState, 0x37) == 0) {
                break;
            }
            CModelAnimActor_EnableControllers(self, 0);
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableMoogooMonkey_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0x1f: {
            self->SetScale(Fx32(0), Fx32(0), Fx32(0));
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableFurnace_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16: {
            if (self->id == 19) {
                self->flags |= 0x40000;
                self->SetScale(Fx32(0x1800), Fx32(0x1800), Fx32(0x1800));
            }
            Msg15 params;
            params.kind = self->id - 17;
            Actor_AddController(self, 15, &params, 0);
            if (self->id != 22) {
                Comp *usable = (Comp *) Mem_New(0x3c, 0, 4);
                if (usable != 0) {
                    usable = CInteractablePainting_Ctor(usable, self, self->id - 17);
                }
                self->comp = usable;
            } else {
                Msg26 extraParams;
                Actor_AddController(self, 26, &extraParams, 0);
                Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
                if (usable != 0) {
                    usable = CInteractableDecorative_Ctor(usable, self, self->id, 1);
                }
                self->comp = usable;
            }
            NNSi_G3dModifyPolygonAttrMask(GetModel(self->sprite.res), 0, 0x1f0000);
            break;
        }
        case 0x18: {
            s32 plateIndex = Player_GetRoomPlateIndex(&gState->book);
            if (plateIndex != gState->f4800 || Player_IsPlateReady(&gState->book) == 0) {
                self->flags |= 0x82;
                break;
            }
            Tex t(0xffff);
            TexImage_LoadRawWithPalette(&t, data_02117a2c[plateIndex], 32, 32, 4);
            ModelRes_SetImage(&self->sprite, &t);
            Comp *usable = (Comp *) Mem_New(0x24, 0, 4);
            if (usable != 0) {
                usable = CInteractableCountable_Ctor(usable, self, self->id - 23);
            }
            self->comp = usable;
            CModelAnimActor_EnableControllers(self, 0);
            self->f14d = 1;
            break;
        }
        case 0x28: {
            Actor_PlayAnim(self, 40, 1, 1, 0);
            self->sound = Sound_PlayAt(0x269, &self->pos);
            break;
        }
        case 0x37: {
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableBrochureRack_Ctor(usable, self);
            }
            self->comp = usable;
            CInteractableBrochureRack_SetStockTexture(usable, gState->f44bd);
            CModelAnimActor_EnableControllers(self, 0);
            break;
        }
        case 0x38: {
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableLawnChair_Ctor(usable, self);
            }
            self->comp = usable;
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            break;
        }
        case 0x2f: {
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractablePileOfMoney_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0x39: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableCouch_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            break;
        }
        case 0x3a: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableCouch_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            break;
        }
        case 0x3b: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x64, 0, 4);
            if (usable != 0) {
                usable = CInteractableBed_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            break;
        }
        case 0x3c: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableCouch_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            break;
        }
        case 0x3d: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x64, 0, 4);
            if (usable != 0) {
                usable = CInteractableBed_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            break;
        }
        case 0x3e: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableSink_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg36 params;
            Actor_AddController(self, 36, &params, 0);
            break;
        }
        case 0x3f: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableToilet_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            break;
        }
        case 0x40: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableCouch_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            break;
        }
        case 0x41: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x64, 0, 4);
            if (usable != 0) {
                usable = CInteractableBed_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            break;
        }
        case 0x42: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x64, 0, 4);
            if (usable != 0) {
                usable = CInteractableBed_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            break;
        }
        case 0x43: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x64, 0, 4);
            if (usable != 0) {
                usable = CInteractableBed_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            break;
        }
        case 0x44: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableToilet_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            break;
        }
        case 0x45: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableSink_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg36 params;
            Actor_AddController(self, 36, &params, 0);
            break;
        }
        case 0x46: {
            self->flags &= ~0x10000000;
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableCouch_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            break;
        }
        case 0x17: {
            self->flags |= 0x400;
            Comp *usable = (Comp *) Mem_New(0x24, 0, 4);
            if (usable != 0) {
                usable = CInteractableCountable_Ctor(usable, self, self->id - 23);
            }
            self->comp = usable;
            CModelAnimActor_EnableControllers(self, 0);
            break;
        }
        case 0x19:
        case 0x1a: {
            Comp *usable = (Comp *) Mem_New(0x24, 0, 4);
            if (usable != 0) {
                usable = CInteractableCountable_Ctor(usable, self, self->id - 23);
            }
            self->comp = usable;
            self->f14d = 1;
            CModelAnimActor_EnableControllers(self, 0);
            break;
        }
        case 0x21: {
            Msg60 params;
            void *mainHandle = Actor_AddController(self, 60, &params, 0);
            Comp *usable     = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableCowthulu_Ctor(usable, self);
            }
            self->comp = usable;
            Msg72 extraParams;
            Actor_AddController(self, 72, &extraParams, mainHandle);
            Actor_PlayAnim(self, 39, 0, 1, 0);
            break;
        }
        case 0x22:
        case 0x2c: {
            self->comp = 0;
            Actor_PlayAnim(self, 0, 1, 1, 0);
            break;
        }
        case 0x23: {
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableFreezerMeat_Ctor(usable, self);
            }
            self->comp = usable;
            Actor_PlayAnim(self, 0, 0, 1, 0);
            break;
        }
        case 0x24: {
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableSarco_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0x25: {
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractablePyramid_Ctor(usable, self);
            }
            self->comp = usable;
            Actor_PlayAnim(self, 0, 1, 1, 0);
            Actor_PlayAnim(self, 200, 1, 1, 0);
            self->sound = Sound_PlayAt(0x269, &self->pos);
            break;
        }
        case 0x27: {
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableBlueprints_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0x26: {
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableBrandingIron_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0xe: {
            Msg59 params;
            params.kind = 39;
            Actor_AddController(self, 59, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableStatPanel_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0xf: {
            Msg59 params;
            params.kind = 34;
            Actor_AddController(self, 59, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableStatPanel_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0x35: {
            Actor_PlayAnim(self, 200, 1, 1, 0);
            break;
        }
        case 0x36: {
            Actor_PlayAnim(self, 200, 1, 1, 0);
            break;
        }
        case 0x53:
        case 0x54:
        case 0x55:
        case 0x56:
        case 0x57:
        case 0x58:
        case 0x59:
        case 0x5a:
        case 0x5b: {
            Msg31 params;
            Actor_AddController(self, 31, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableFridge_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Tex t(0xffff);
            TexImage_LoadRawWithPalette(&t, data_02117940[self->id - 83], 64, 64, 4);
            ModelRes_SetImage(&self->sprite, &t);
            Actor_PlayAnim(self, 0, 0, 1, 0);
            break;
        }
        case 0x6a:
        case 0x6b:
        case 0x6c:
        case 0x6d:
        case 0x6e:
        case 0x6f:
        case 0x70:
        case 0x71:
        case 0x72:
        case 0x73: {
            Msg14 params;
            if (isNew != 0) {
                Actor_AddController(self, 14, &params, 0);
            }
            Comp *usable = (Comp *) Mem_New(0x64, 0, 4);
            if (usable != 0) {
                usable = CInteractableBed_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Tex t(0xffff);
            TexImage_LoadRawWithPalette(&t, data_021179a0[self->id - 106], 32, 32, 4);
            ModelRes_SetImage(&self->sprite, &t);
            break;
        }
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7a:
        case 0x7b:
        case 0x7c:
        case 0x7d:
        case 0x7e:
        case 0x7f: {
            Msg14 params;
            if (isNew != 0) {
                Actor_AddController(self, 14, &params, 0);
            }
            Comp *usable = (Comp *) Mem_New(0x64, 0, 4);
            if (usable != 0) {
                usable = CInteractableBed_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Tex t(0xffff);
            TexImage_LoadRawWithPalette(&t, data_021179a0[self->id - 106], 64, 64, 4);
            ModelRes_SetImage(&self->sprite, &t);
            break;
        }
        case 0x80:
        case 0x81:
        case 0x82:
        case 0x83:
        case 0x84:
        case 0x85:
        case 0x86:
        case 0x87:
        case 0x88:
        case 0x89:
        case 0x8a:
        case 0x8b:
        case 0x8c:
        case 0x8d:
        case 0x8e:
        case 0x8f: {
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableCouch_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Tex t(0xffff);
            TexImage_LoadRawWithPalette(&t, data_02117980[self->id - 128], 64, 64, 4);
            ModelRes_SetImage(&self->sprite, &t);
            break;
        }
        case 0x90:
        case 0x91:
        case 0x92:
        case 0x93:
        case 0x94: {
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableCouch_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Tex t(0xffff);
            TexImage_LoadRawWithPalette(&t, data_02117934[self->id - 144], 64, 64, 4);
            ModelRes_SetImage(&self->sprite, &t);
            break;
        }
        case 0x95: {
            Msg14 params;
            Actor_AddController(self, 14, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableCouch_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0x96:
        case 0x97:
        case 0x98:
        case 0x99:
        case 0x9a:
        case 0x9b:
        case 0x9c:
        case 0x9d:
        case 0x9e:
        case 0x9f: {
            Msg25 params;
            Actor_AddController(self, 25, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableDanishDresser_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Tex t(0xffff);
            TexImage_LoadRawWithPalette(&t, data_02117954[self->id - 150], 64, 64, 4);
            ModelRes_SetImage(&self->sprite, &t);
            break;
        }
        case 0x5c:
        case 0x5f:
        case 0x60:
        case 0x62:
        case 0x63:
        case 0x64:
        case 0x66: {
            Msg26 params;
            void *mainHandle = Actor_AddController(self, 26, &params, 0);
            Comp *usable     = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableDecorative_Ctor(usable, self, self->id, 0);
            }
            self->comp = usable;
            switch (self->id) {
                case 96:
                    Actor_PlayAnim(self, 0, 1, 1, 0);
                    break;
                case 178:
                    Actor_PlayAnim(self, 200, 1, 1, 0);
                    break;
                case 102: {
                    Msg72 extraParams;
                    Actor_AddController(self, 72, &extraParams, mainHandle);
                    Actor_PlayAnim(self, 39, 0, 1, 0);
                    break;
                }
            }
            break;
        }
        case 0x68: {
            Msg64 params;
            Actor_AddController(self, 64, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableTV_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Tex t(0xffff);
            TexImage_LoadRawWithPalette(&t, 0x2039, 32, 64, 4);
            TexImage_SetPaletteSize(&t, 0x400);
            ModelRes_SetImage(&self->sprite, &t);
            ModelRes_LoadPaletteData(&self->sprite, 1, RomBin_Get(0x1a32), 0x200, 0, 0);
            break;
        }
        case 0x61: {
            Msg26 params;
            Actor_AddController(self, 26, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableDecorative_Ctor(usable, self, self->id, 0);
            }
            self->comp = usable;
            Actor_PlayAnim(self, 0, 1, 1, 0);
            break;
        }
        case 0x5d: {
            Msg57 params;
            Actor_AddController(self, 57, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableBunyip_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Actor_PlayAnim(self, 0, 1, 1, 0);
            break;
        }
        case 0x67: {
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableComputer_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0x5e:
        case 0x65:
        case 0xa0:
        case 0xa2: {
            Msg26 params;
            Actor_AddController(self, 26, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableDecorative_Ctor(usable, self, self->id, 1);
            }
            self->comp = usable;
            if (self->id == 101) {
                Actor_PlayAnim(self, 0, 1, 1, 0);
                Actor_PlayAnim(self, 200, 1, 1, 0);
            }
            break;
        }
        case 0xa3: {
            Msg26 params;
            Actor_AddController(self, 26, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableDecorative_Ctor(usable, self, self->id, 1);
            }
            self->comp = usable;
            if ((gState->flags & 0x20) != 0) {
                self->comp->f1c = 0;
            }
            break;
        }
        case 0xe9:
        case 0xea:
        case 0xeb:
        case 0xec:
        case 0xed:
        case 0xee:
        case 0xef:
        case 0xf0:
        case 0xf1:
        case 0xf2:
        case 0xf3:
        case 0xf4: {
            Msg36 params;
            Actor_AddController(self, 36, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableSink_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Tex t(0xffff);
            TexImage_LoadRawWithPalette(&t, data_02117968[self->id - 233], 32, 32, 4);
            ModelRes_SetImage(&self->sprite, &t);
            break;
        }
        case 0xb9:
        case 0xba:
        case 0xbb:
        case 0xbc:
        case 0xbd:
        case 0xbe:
        case 0xbf:
        case 0xc0:
        case 0xc1:
        case 0xc2:
        case 0xc3:
        case 0xc4:
        case 0xc5:
        case 0xc6:
        case 0xc7:
        case 0xc8:
        case 0xc9:
        case 0xca:
        case 0xcb:
        case 0xcc:
        case 0xcd:
        case 0xce:
        case 0xcf:
        case 0xd0: {
            Msg37 params;
            if (isNew != 0) {
                Actor_AddController(self, 37, &params, 0);
            }
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableShower_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Tex t(0xffff);
            TexImage_LoadRawWithPalette(&t, data_021179cc[self->id - 185], 32, 32, 4);
            ModelRes_SetImage(&self->sprite, &t);
            break;
        }
        case 0xd1:
        case 0xd2:
        case 0xd3:
        case 0xd4:
        case 0xd5:
        case 0xd6:
        case 0xd7:
        case 0xd8:
        case 0xd9:
        case 0xda:
        case 0xdb:
        case 0xdc:
        case 0xdd:
        case 0xde:
        case 0xdf:
        case 0xe0:
        case 0xe1:
        case 0xe2:
        case 0xe3:
        case 0xe4:
        case 0xe5:
        case 0xe6:
        case 0xe7:
        case 0xe8: {
            Msg14 params;
            if (isNew != 0) {
                Actor_AddController(self, 14, &params, 0);
            }
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableToilet_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Tex t(0xffff);
            TexImage_LoadRawWithPalette(&t, data_021179fc[self->id - 209], 32, 32, 4);
            ModelRes_SetImage(&self->sprite, &t);
            break;
        }
        case 0xa4: {
            Msg49 params;
            params.kind = Random_GetRange(0, 10);
            Actor_AddController(self, 49, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableArcade_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xa5: {
            Msg49 params;
            params.kind = 0;
            Actor_AddController(self, 49, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableArcade_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xaa: {
            Msg49 params;
            params.kind = 5;
            Actor_AddController(self, 49, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableArcade_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xab: {
            Msg49 params;
            params.kind = 6;
            Actor_AddController(self, 49, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableArcade_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xa6: {
            Msg49 params;
            params.kind = 1;
            Actor_AddController(self, 49, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableArcade_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xa7: {
            Msg49 params;
            params.kind = 3;
            Actor_AddController(self, 49, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableArcade_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xa8: {
            Msg49 params;
            params.kind = 4;
            Actor_AddController(self, 49, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableArcade_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xa9: {
            Msg49 params;
            params.kind = 2;
            Actor_AddController(self, 49, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableArcade_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xac: {
            Msg49 params;
            params.kind = 7;
            Actor_AddController(self, 49, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableArcade_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xad: {
            Msg49 params;
            params.kind = 8;
            Actor_AddController(self, 49, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableArcade_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xae: {
            Msg49 params;
            params.kind = 0;
            Actor_AddController(self, 49, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableArcade_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xaf: {
            Msg49 params;
            params.kind = 0;
            Actor_AddController(self, 49, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableArcade_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xb0: {
            Msg49 params;
            params.kind = 0;
            Actor_AddController(self, 49, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableArcade_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xb1: {
            Msg58 params;
            Actor_AddController(self, 58, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableBubbler_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Actor_PlayAnim(self, 39, 1, 1, 0);
            break;
        }
        case 0xb2: {
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableDanceMachine_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Actor_PlayAnim(self, 200, 1, 1, 0);
            break;
        }
        case 0xa1: {
            Msg67 params;
            Actor_AddController(self, 67, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x30, 0, 4);
            if (usable != 0) {
                usable = CInteractableMoneyMachine_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xb7: {
            Msg65 params;
            Actor_AddController(self, 65, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableTreadmill_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0x69: {
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableXamStereo_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            Actor_PlayAnim(self, 0, 1, 1, 0);
            break;
        }
        case 0xb3:
        case 0xb6: {
            Msg46 params;
            Actor_AddController(self, 46, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableModBed_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xb4: {
            Msg53 params;
            Actor_AddController(self, 53, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableSkyDive_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0xf5: {
            Msg68 params;
            Actor_AddController(self, 68, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableLottery_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0xb5: {
            Msg44 params;
            Actor_AddController(self, 44, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableSlotMachine_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0xb8: {
            Msg56 params;
            Actor_AddController(self, 56, &params, 0);
            Comp *usable = (Comp *) Mem_New(0x5c, 0, 4);
            if (usable != 0) {
                usable = CInteractableZoltron_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            break;
        }
        case 0x104: {
            Msg28 params;
            Actor_AddController(self, 28, &params, 0);
            break;
        }
        case 0x105: {
            Msg66 params;
            Actor_AddController(self, 66, &params, 0);
            Msg28 extraParams;
            Actor_AddController(self, 28, &extraParams, 0);
            CObjBgCollision_AddShape(&self->player, 0, -1);
            Track *shape = CObjBgCollision_GetMainShape(&self->player);
            shape->speed = Fx32(0x2000);
            shape->f14   = 0;
            shape->f16   = 0x40;
            self->flags |= 0x100;
            break;
        }
        case 0x14a: {
            Msg10 params;
            Actor_AddController(self, 10, &params, 0);
            break;
        }
        case 0x4: {
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableVacuum_Ctor(usable, self);
            }
            self->comp = usable;
            CModelAnimActor_EnableControllers(self, 0);
            break;
        }
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4a:
        case 0x4b: {
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableSkillpoint_Ctor(usable, self);
            }
            self->comp = usable;
            Actor_PlayAnim(self, 0, 1, 1, 0);
            CModelAnimActor_EnableControllers(self, 0);
            break;
        }
        case 0x5:
        case 0x128: {
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableRatsuit_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
        case 0x2: {
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableElevator_Ctor(usable, self);
            }
            self->comp = usable;
            CModelAnimActor_EnableControllers(self, 0);
            NNSi_G3dModifyPolygonAttrMask(GetModel(self->sprite.res), 0, 0x1f0000);
            break;
        }
        case 0xfd: {
            Comp *usable = (Comp *) Mem_New(0x30, 0, 4);
            if (usable != 0) {
                usable = CInteractableCellphone_Ctor(usable, self, self->id);
            }
            self->comp = usable;
            CModelAnimActor_EnableControllers(self, 0);
            break;
        }
        case 0x101: {
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableIck_Ctor(usable, self);
            }
            self->comp = usable;
            CModelAnimActor_EnableControllers(self, 0);
            break;
        }
        case 0x112:
        case 0x11c:
        case 0x11d:
        case 0x11e: {
            self->flags |= 0x400;
            break;
        }
        case 0x10e:
        case 0x10f:
        case 0x110:
        case 0x111:
        case 0x113:
        case 0x114:
        case 0x11a:
        case 0x11b: {
            self->comp = 0;
            break;
        }
        case 0x2a: {
            Actor_PlayAnim(self, 39, 0, 1, 0);
            Comp *usable = (Comp *) Mem_New(0x20, 0, 4);
            if (usable != 0) {
                usable = CInteractableEgyptStatue_Ctor(usable, self);
            }
            self->comp = usable;
            break;
        }
    }
}
