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

struct ModelView {
    u8 pad[0x50];
    Fx32 x;
    Fx32 y;
};

struct Def {
    u8 x;
    u8 y;
    u8 pad[4];
    u16 x6;
    u8 x8[0x10];
    u16 x18;
    u8 pad2[6];
};

struct Ent {
    ModelView *model;
    void *x2c;
    s32 x30;
    u16 x34;
    s8 id;
    u8 x37;
};

struct Obj {
    u8 pad[0x28];
    Ent ent[3];
};

typedef u16 Pal[16];

extern "C" {
extern s8 gAutopsyLayers[][3];
extern Def gAutopsyOrgans[];
extern s32 gScreen;
extern u8 data_ov000_0214eba0[];

void *Mem_New(u32 size, s32 heap, s32 align);
ModelView *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(ModelView *, s32);
void CActorSprite_SetResource(ModelView *, void *);
void CActorSprite_SetPriority(ModelView *, s32);
s32 RomBin_Load(u16);
void *Palette_StartAnimation(void *, u16 *, s32, void *, Fx32);
}

/* Creates the three organs of layer layer from gAutopsyLayers: sprite, damage palette animation and shape mask; id
 * 5 means empty slot. */
extern "C" void CAlienAutopsy_LoadOrgans(Obj *self, s32 layer) {
    s32 i;
    Def *organDef;
    void *p;
    s8 organId;
    void *paletteAnim;

    for (i = 0; i < 3; i++) {
        organId = gAutopsyLayers[layer][i];
        if (organId != -1) {
            organDef        = &gAutopsyOrgans[organId];
            self->ent[i].id = organId;
            p               = Mem_New(0x74, 0, 4);
            if (p != 0) {
                p = CActorSprite_CtorAlloc(p, 0);
            }
            self->ent[i].model    = (ModelView *) p;
            self->ent[i].model->x = Fx32(organDef->x << 12);
            self->ent[i].model->y = Fx32(organDef->y << 12);
            CActorSprite_SetPaletteSlot(self->ent[i].model, i + 7);
            CActorSprite_SetResource(self->ent[i].model, organDef->x8);
            CActorSprite_SetPriority(self->ent[i].model, 3);
            paletteAnim = Mem_New(0x18, 3, 4);
            if (paletteAnim != 0) {
                paletteAnim = Palette_StartAnimation(paletteAnim, &((Pal *) (0x5000200 + (gScreen << 10)))[i + 7][1],
                                                     RomBin_Load(organDef->x18) + 2, data_ov000_0214eba0, Fx32(0));
            }
            self->ent[i].x2c = paletteAnim;
            self->ent[i].x30 = RomBin_Load(organDef->x6);
            self->ent[i].x34 = 0;
            self->ent[i].x37 = 0;
        } else {
            self->ent[i].id = 5;
        }
    }
}
