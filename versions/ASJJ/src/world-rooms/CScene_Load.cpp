/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

struct Thing {
    s32 vt;
    u32 flags;
    u8 pad8[0x14c - 8];
    u8 f14c[0x1a8 - 0x14c];
    u8 *mdl;
    u8 pad1ac[0x1f8 - 0x1ac];
    u16 f1f8;
    u8 pad1fa[0x214 - 0x1fa];
};

struct Pal {
    u16 id;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
};

struct Desc {
    u16 *parts;
    u16 f4;
    u16 cnt;
};

struct Sel {
    u8 id;
    u8 v[5];
};

struct Obj {
    s32 vt;
    s32 id;
    Thing *things[6];
    void *anims[6];
    Pal *pal;
    void *f3c;
};

extern "C" {
extern const Sel gRoomScriptSets[12];
extern u8 *gState;
u16 Room_GetCollisionFile(s32);
void *Mem_New(s32, s32, s32);
void Resource_AcquireRef(void *, u16);
u16 Room_GetModelCount(s32);
Thing *CModelAnimActor_CtorStandalone(void *);
Desc *Room_GetModelDesc(s32, s32);
void CModelAnimActor_SetModel(void *, s32, u16, void *);
void CModelAnimActor_EnableControllers(void *, s32);
void NNSi_G3dModifyMatFlag(void *, s32, u32);
void NNSi_G3dModifyPolygonAttrMask(void *, s32, u32);
u16 Room_GetSpecialModelIndex(s32);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void *CollisionFade_Ctor(void *, void *);
void CollisionFade_BuildGroups(void *);
void CollisionFade_Install(void *);
void CScene_UpdateNightNodes(Obj *);
u16 Room_GetScriptFile(s32);
s32 State_GetFlag(void *, s32);
void *RomBin_Load(u16);
void *RoomScripts_Ctor(void *, void *, u16);
s32 Time_GetDayPeriod(void *);
u16 Room_GetMusic(s32, s32);
void Music_Play(u32);
void MusicSong_Play(s32, s32);
void Music_StopAll(void);
}

static inline void *GetMdl(u8 *set) {
    return set + *(s32 *) (set + *(u16 *) (set + 0xe) + 0xc);
}

static inline u8 FindSel(s32 id) {
    u32 i;
    const Sel *p = gRoomScriptSets;
    for (i = 0; i < 12; i++, p++) {
        if (p->id == (u8) id) {
            u8 k = gState[0x2f80];
            u8 r = p->v[k];
            if (id == 0x13 && k == 3 && State_GetFlag(gState, 0x2f)) {
                r = p->v[4];
            }
            return r;
        }
    }
    return 1;
}

/* Loads room +4: 3D models (six at most), fading walls, scripts chosen by the mission (gRoomScriptSets) and the
 * room music or the one picked by the player. */
extern "C" void CScene_Load(Obj *self) {
    u16 i;
    u32 music;

    if (Room_GetCollisionFile(self->id) != 0xffff) {
        Pal *collision = (Pal *) Mem_New(0x14, 3, 4);
        if (collision != 0) {
            u16 id         = Room_GetCollisionFile(self->id);
            collision->f8  = 0;
            collision->fc  = 0;
            collision->f10 = 0;
            Resource_AcquireRef(collision, id);
        }
        self->pal = collision;
    }
    for (i = 0; i < Room_GetModelCount(self->id); i++) {
        void *modelActor = Mem_New(0x214, 3, 4);
        if (modelActor != 0) {
            modelActor = CModelAnimActor_CtorStandalone(modelActor);
        }
        self->things[i] = (Thing *) modelActor;
        CModelAnimActor_SetModel(self->things[i], 3, i, Room_GetModelDesc(self->id, i));
        self->things[i]->flags &= ~4;
        self->things[i]->flags |= 0x20040;
        CModelAnimActor_EnableControllers(self->things[i], 0);
        NNSi_G3dModifyMatFlag(GetMdl(self->things[i]->mdl), 1, 0x40);
        NNSi_G3dModifyMatFlag(GetMdl(self->things[i]->mdl), 1, 0x80);
        NNSi_G3dModifyPolygonAttrMask(GetMdl(self->things[i]->mdl), 1, 0x3f000000);
        if (i == Room_GetSpecialModelIndex(self->id)) {
            self->things[i]->flags |= 0x10000;
            NNSi_G3dModifyMatFlag(GetMdl(self->things[i]->mdl), 0, 0x400);
        }
        if (Room_GetModelDesc(self->id, i)->cnt != 0) {
            s32 animCount = Room_GetModelDesc(self->id, i)->cnt;
            s32 j;
            self->things[i]->f1f8 &= ~0x40;
            for (j = 0; j < animCount; j++) {
                Actor_PlayAnim(self->things[i], Room_GetModelDesc(self->id, i)->parts[j * 3], 1, 1, 0);
            }
        }
        if (Room_GetModelDesc(self->id, i)->parts[2] != 0xffff) {
            void *fade = Mem_New(0x10, 3, 4);
            if (fade != 0) {
                fade = CollisionFade_Ctor(fade, self->things[i]->f14c);
            }
            self->anims[i] = fade;
            CollisionFade_BuildGroups(self->anims[i]);
            CollisionFade_Install(self->anims[i]);
        }
    }
    CScene_UpdateNightNodes(self);
    if (Room_GetScriptFile(self->id) != 0xffff) {
        void *q = Mem_New(0x18, 3, 4);
        if (q != 0) {
            u8 scriptSet = FindSel(self->id);
            q            = RoomScripts_Ctor(q, RomBin_Load(Room_GetScriptFile(self->id)), scriptSet);
        }
        self->f3c = q;
    }
    music = gState[self->id + 0x44a4];
    if (*(u32 *) gState & 0x20) {
        music = 0x16;
    } else if (music == 0x2a) {
        music = Room_GetMusic(self->id, Time_GetDayPeriod(((GameState *) gState)->date));
    }
    if (music < 0x2a) {
        Music_Play(music);
    } else if (music > 0x2a) {
        MusicSong_Play(music - 0x2b, 0);
    } else {
        Music_StopAll();
    }
}
