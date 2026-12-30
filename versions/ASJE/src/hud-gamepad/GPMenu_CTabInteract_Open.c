/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} W;

typedef struct {
    u8 pad0[0xc];
    u8 *xc;
    u8 pad10[0x18 - 0x10];
    s32 q[9];
    s32 head;
    s32 count;
    u8 *a[5];
    u8 *b;
    u8 *c[4];
    u8 *d[4];
    s32 x7c;
    u8 pad80[0x300 - 0x80];
    u8 **x300;
    u8 pad304[0x311 - 0x304];
    u8 x311;
    u8 pad312[2];
    s32 x314;
    u8 pad318[4];
    u8 x31c;
    u8 x31d;
} Obj;

typedef struct {
    u8 *(**vt)(void *);
} VObj;

extern u8 data_0211f77c[];
extern u8 data_0211f784[];
extern u8 data_0211f79c[];
extern u8 GPMenu_CInteractSelector_vtable[];
extern u8 data_0211f7a4[];

u8 *Mem_New(s32, s32, s32);
u8 *CActorSprite_CtorAlloc(u8 *, s32);
void CActorSprite_SetResource(u8 *, void *);
void IActorStylus_Ctor(u8 *, u16);
void IActorStylus_SetRegionBox(u8 *, W, W, W, W);
s32 FX_ModS32(s32, s32);
void Text_SetFont(s32, s32, s32);
void Bg_ClearLayerWithTile(s32, s32);
void Bg_SetScroll(s32, s32, s32);
void GPMenu_CTabInteract_DrawTargetName(void *);
void GPMenu_CCore_SetPortrait(void *, u16, u16);

/* Opens the Interact tab: creates the 5-cell strip, the frame, 4 action buttons and the queue of 9 icon numbers,
 * then shows the target. */
void GPMenu_CTabInteract_Open(Obj *self) {
    u8 locals[0x3c];
    u8 *core;
    s32 i;
    u8 *sprite;
    s32 slotX;
    s32 m;
    s32 j;
    u8 **target;
    u8 *portrait;
    s32 coord;

    core                     = self->xc;
    *(s32 *) (core + 0xd4)   = 0x38;
    *(s32 *) (core + 0xd8)   = 0x28;
    *(s32 *) (core + 0xdc)   = 0x3b;
    *(s32 *) (core + 0xe0)   = 0x2b;
    *(s32 *) (locals + 0x0c) = 0xa7000;
    for (i = 0; i < 5; i++) {
        sprite = Mem_New(0x74, 0, 4);
        if (sprite != NULL) {
            sprite = CActorSprite_CtorAlloc(sprite, (u16) i);
        }
        self->a[i]                   = sprite;
        *(u32 *) (self->a[i] + 0x14) = (*(u32 *) (self->a[i] + 0x14) & ~0xf000) | 0x5000;
        *(u32 *) (self->a[i] + 0x14) = (*(u32 *) (self->a[i] + 0x14) & ~0xc00) | 0xc00;
        *(u32 *) (self->a[i] + 0x10) &= ~0xc00;
        *(u32 *) (self->a[i] + 0x10) &= ~0x2000;
        *(u32 *) (self->a[i] + 4) |= 1;
        self->a[i][0x49] |= 1;
        self->a[i][0x4a] = 1;
        CActorSprite_SetResource(self->a[i], data_0211f77c);
        slotX                    = (i - 2) << 12;
        *(s32 *) (locals + 0x08) = slotX;
        *(s32 *) (locals + 0x30) = slotX;
        slotX                    = ((s64) slotX * 0x22000 + 0x800) >> 12;
        *(s32 *) (locals + 0x04) = slotX;
        *(s32 *) (locals + 0x34) = slotX;
        slotX += 0x58000;
        *(s32 *) (locals + 0x00)     = slotX;
        *(s32 *) (locals + 0x14)     = slotX;
        *(s32 *) (self->a[i] + 0x50) = slotX;
        coord                        = *(s32 *) (locals + 0x0c);
        *(s32 *) (locals + 0x18)     = coord;
        *(s32 *) (self->a[i] + 0x54) = coord;
    }
    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->b                   = sprite;
    *(u32 *) (self->b + 0x14) = (*(u32 *) (self->b + 0x14) & ~0xf000) | 0x6000;
    *(u32 *) (self->b + 0x14) = (*(u32 *) (self->b + 0x14) & ~0xc00) | 0x400;
    *(u32 *) (self->b + 0x10) &= ~0xc00;
    *(u32 *) (self->b + 0x10) &= ~0x2000;
    CActorSprite_SetResource(self->b, data_0211f784);
    *(s32 *) (locals + 0x10)  = 0xa7000;
    *(s32 *) (locals + 0x1c)  = 0xa7000;
    *(s32 *) (self->b + 0x54) = 0xa7000;
    *(u32 *) (self->b + 4) &= ~1;
    for (m = 0; m < 4; m++) {
        sprite = Mem_New(0x74, 0, 4);
        if (sprite != NULL) {
            sprite = CActorSprite_CtorAlloc(sprite, (u16) m);
        }
        self->c[m]                   = sprite;
        *(u32 *) (self->c[m] + 0x14) = (*(u32 *) (self->c[m] + 0x14) & ~0xf000) | 0x5000;
        *(u32 *) (self->c[m] + 0x14) = (*(u32 *) (self->c[m] + 0x14) & ~0xc00) | 0x400;
        *(u32 *) (self->c[m] + 0x10) &= ~0xc00;
        *(u32 *) (self->c[m] + 0x10) &= ~0x2000;
        self->c[m][0x49] |= 1;
        self->c[m][0x4a] = 2;
        CActorSprite_SetResource(self->c[m], data_0211f79c);
        sprite = Mem_New(0x98, 0, 4);
        if (sprite != NULL) {
            IActorStylus_Ctor(sprite, (u16) m);
            *(u8 **) sprite           = GPMenu_CInteractSelector_vtable;
            *(Obj **) (sprite + 0x90) = self;
            sprite[0x95]              = 0;
            *(u32 *) (sprite + 0x14) &= ~0xc00;
            *(u32 *) (sprite + 0x10) &= ~0xc00;
            *(u16 *) (sprite + 0x24) = 0xffff;
            *(u32 *) (sprite + 4) &= ~1;
            *(u32 *) (sprite + 0x14) = (*(u32 *) (sprite + 0x14) & ~0xf000) | 0x1000;
            CActorSprite_SetResource(sprite, data_0211f7a4);
            *(s32 *) (locals + 0x2c) = 0x20000;
            *(s32 *) (locals + 0x28) = 0;
            *(s32 *) (locals + 0x24) = 0;
            *(s32 *) (locals + 0x20) = -0x20000;
            IActorStylus_SetRegionBox(sprite, *(W *) (locals + 0x20), *(W *) (locals + 0x24), *(W *) (locals + 0x28),
                                      *(W *) (locals + 0x2c));
        }
        self->d[m] = sprite;
    }
    self->head  = 0;
    self->count = 0;
    self->x300  = NULL;
    self->x7c   = 0;
    self->x31d  = 0;
    for (j = 0; j < 9; j++) {
        self->q[FX_ModS32(self->head + self->count, 9)] = j;
        self->count++;
    }
    Text_SetFont(3, 0, 0);
    Bg_ClearLayerWithTile(1, 0);
    Bg_SetScroll(3, 0x380000, 0x280000);
    self->x311 = *(s32 *) (self->xc + 0x6c) != 2;
    self->x31c = 0;
    self->x314 = 1;
    GPMenu_CTabInteract_DrawTargetName(self);
    target = self->x300;
    if (target == NULL || (portrait = *(u8 **) (*target + 0x130)) == NULL || *(s32 *) ((u8 *) target + 4) == 2) {
        GPMenu_CCore_SetPortrait(self->xc, 0xffff, 0xffff);
    } else {
        portrait = ((VObj *) portrait)->vt[7](portrait);
        GPMenu_CCore_SetPortrait(self->xc, *(u16 *) (portrait + 0xa), *(u16 *) (portrait + 0xc));
    }
}
