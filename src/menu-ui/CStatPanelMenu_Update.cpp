/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

extern "C" {
s32 FX_Div(s32, s32);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    s32 Int() const {
        return v >> 12;
    }
};

typedef struct {
    u16 pri : 2;
    u16 chr : 4;
    u16 mos : 1;
    u16 col : 1;
    u16 scr : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

struct Obj {
    u8 pad[0x24];
    void *items[5];
    s32 idx;
    s32 state;
    s32 cur;
    s32 total;
};

extern "C" {
extern s32 gScreen;
extern u8 gActorLists[];
extern BgCnt data_ov014_0214b2a8;
void ActorList_DestroyAll(u8 *);
void Bg_SetControl(s32, BgCnt);
void IStatScreen_OpenWithBackButton(void *);

/* Handles the 16-frame fade between two pages: state 1, fade out then destroy the icons; state 2, open and show
 * page +0x38. */
void CStatPanelMenu_Update(Obj *self) {
    s32 eva = 16;
    s32 evb = 0;

    if (self->total != 0) {
        Fx32 ratio = Fx32(self->cur << 12) / Fx32(self->total << 12);
        eva        = (ratio * Fx32(0x10000)).Int();
        evb        = ((Fx32(0x1000) - ratio) * Fx32(0x10000)).Int();
    }
    switch (self->state) {
        case 0:
            break;
        case 2:
            if (self->cur == 0) {
                BgCnt c2 = data_ov014_0214b2a8;
                c2.scr += self->idx;
                IStatScreen_OpenWithBackButton(self->items[self->idx]);
                Bg_SetControl(1, c2);
            }
            if (self->cur == self->total) {
                self->state = 0;
                self->total = 0;
                self->cur   = 0;
            }
            break;
        case 1:
            if (self->cur == self->total) {
                ActorList_DestroyAll(gActorLists + gScreen * 0x34);
                self->state = 2;
                self->cur   = -1;
                self->total = 16;
            }
            evb ^= eva;
            eva ^= evb;
            evb ^= eva;
            break;
    }
    *(u16 *) REG_BLDCNT_SUB   = 0xc52;
    *(u16 *) REG_BLDALPHA_SUB = eva | (evb << 8);
    if (self->total != 0) {
        self->cur++;
    }
}
}
