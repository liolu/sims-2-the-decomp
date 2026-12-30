/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;

typedef struct Obj Obj;
typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fc;
    void (*fn10)(Obj *);
    void (*fn14)(Obj *);
} VT;
struct Obj {
    VT *vt;
};

typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x94 - 8];
    s32 state;
} Btn;

typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x94 - 8];
    u8 state;
} Btn2;

typedef struct {
    u8 pad0[0x2a];
    U16One pal[5];
    Obj *objs[10];
    s32 f5c[2];
    s32 cur;
    s32 mode;
    s32 f6c;
    s32 f70;
    u8 f74;
    u8 pad75[0x80 - 0x75];
    u8 f80[0x10c - 0x80];
    Btn *btn1;
    Btn2 *btn2;
} Self;

void Palette_LoadBgData(void *, s32, s32);
void Bg_SetControl(s32, U16One);
void GPMenu_CCore_Resume(Self *);
void Palette_LoadObjFile(s32, s32, s32);
u8 GPMenu_HasPendingCall(void *);
u8 GPMenu_GetPhoneByte0(void *);
u8 GPMenu_HasCellPhone(void *);
void GPMenu_SetSpriteFlags(void *, s32);
void GPMenu_ClearSpriteFlags(void *, s32);
int GPMenu_TestFlagBit(int *, int);
s32 GPMenu_IsSpriteVisible(void *);
void *CActorSprite_PlayAnimScript(void *, s32, s32);
u8 GPMenu_IsRatarangTargetNear(void *);
void GPMenu_CCore_UpdatePortrait(Self *);
void GPMenu_CCore_UpdateSpin(Self *);
s32 State_GetFlag(void *, s32);
void GPMenu_CCore_UpdateNearbyAlert(Self *);
s32 CControllerManager_GetTopType(void *);
void GPMenu_CCore_Pause(Self *);
void GPMenu_CCore_SwitchTab(Self *, s32);

extern u32 *gState;
extern CPopupManager *gGame;
extern u16 data_0211f364[];
extern u16 *gPad;
extern GameWorld *gWorld;

/* Touch menu loop: opens or updates the current tab, animates the cell phone and Ratarang buttons; START pauses
 * and the A button returns to the Interact tab. */
void GPMenu_CCore_Update(Self *self) {
    Btn *phoneSprite;
    Btn2 *ratarangSprite;
    s32 phoneState;
    u8 ratarangNear;
    s32 i;
    u8 popupDone;
    Obj *tab;

    switch (self->mode) {
        case 2:
            Palette_LoadBgData(self->f80, 0x40, 0x20);
            Bg_SetControl(2, self->pal[self->cur]);
            tab = self->objs[self->cur];
            tab->vt->fn10(tab);
            self->mode = 1;
            break;
        case 1:
            if (*gState & 0x20) {
                self->btn1->flags &= ~1;
                self->btn2->flags |= 1;
            } else {
                self->btn1->flags |= 1;
                self->btn2->flags &= ~1;
            }
            self->mode = 0;
            break;
        case 3:
            popupDone     = gGame->unk_19;
            gGame->unk_19 = 0;
            if (popupDone != 0) {
                GPMenu_CCore_Resume(self);
            }
            break;
        default:
            tab = self->objs[self->cur];
            tab->vt->fn14(tab);
            break;
    }
    if (*gState & 0x20) {
        if (self->f74 == 0) {
            Palette_LoadObjFile(data_0211f364[3], 0x30, 0x10);
            self->f74 = 1;
        }
    } else {
        if (self->f74 != 0) {
            Palette_LoadObjFile(data_0211f364[2], 0x30, 0x10);
            self->f74 = 0;
        }
    }
    phoneSprite = self->btn1;
    if (GPMenu_HasPendingCall((u8 *) &((GameState *) gState)->unk_3038)) {
        phoneState = 1;
    } else {
        phoneState = 0;
    }
    if (GPMenu_GetPhoneByte0((u8 *) &((GameState *) gState)->unk_3038)) {
        phoneState = 2;
    }
    if (GPMenu_HasCellPhone((u8 *) &((GameState *) gState)->unk_3038)) {
        GPMenu_SetSpriteFlags(phoneSprite, 1);
    } else {
        GPMenu_ClearSpriteFlags(phoneSprite, 1);
    }
    if (GPMenu_TestFlagBit((int *) gState, 5) == 0) {
        GPMenu_SetSpriteFlags(phoneSprite, 1);
    } else {
        GPMenu_ClearSpriteFlags(phoneSprite, 1);
    }
    if (GPMenu_IsSpriteVisible(phoneSprite) && phoneState != phoneSprite->state) {
        if (phoneState == 0) {
            CActorSprite_PlayAnimScript(phoneSprite, 0x7a2, 0);
            GPMenu_ClearSpriteFlags(phoneSprite, 0x10);
        } else if (phoneState == 2) {
            CActorSprite_PlayAnimScript(phoneSprite, 0x7a3, 0);
            GPMenu_SetSpriteFlags(phoneSprite, 0x10);
        } else {
            CActorSprite_PlayAnimScript(phoneSprite, 0x7a4, 0);
            GPMenu_SetSpriteFlags(phoneSprite, 0x10);
        }
        phoneSprite->state = phoneState;
    }
    ratarangSprite = self->btn2;
    ratarangNear   = GPMenu_IsRatarangTargetNear(ratarangSprite);
    if (GPMenu_TestFlagBit((int *) gState, 5)) {
        GPMenu_SetSpriteFlags(ratarangSprite, 1);
    } else {
        GPMenu_ClearSpriteFlags(ratarangSprite, 1);
    }
    if (GPMenu_IsSpriteVisible(ratarangSprite) && ratarangSprite->state != ratarangNear) {
        if (ratarangNear == 0) {
            CActorSprite_PlayAnimScript(ratarangSprite, 0x1aaa, 0);
            GPMenu_ClearSpriteFlags(ratarangSprite, 0x10);
        } else {
            CActorSprite_PlayAnimScript(ratarangSprite, 0x1aa9, 0);
            GPMenu_SetSpriteFlags(ratarangSprite, 0x10);
        }
        ratarangSprite->state = ratarangNear;
    }
    GPMenu_CCore_UpdatePortrait(self);
    GPMenu_CCore_UpdateSpin(self);
    i = self->f70;
    if (i >= 0) {
        CActorSprite_PlayAnimScript((void *) self->f5c[i], 0x8bb, 0);
        ((Btn *) self->f5c[i])->flags |= 1;
        self->f70 = -1;
    }
    if (State_GetFlag(gState, 3) == 0 && self->cur != 0) {
        GPMenu_CCore_UpdateNearbyAlert(self);
    }
    if ((gPad[3] & 8) && self->f6c == 0 && self->mode == 0 &&
        CControllerManager_GetTopType(((u8 *) gWorld->player) + 0xe0) == 7) {
        GPMenu_CCore_Pause(self);
    }
    if (self->cur == 0) {
        return;
    }
    if ((gPad[3] & 1) == 0) {
        return;
    }
    if (self->f6c != 0) {
        return;
    }
    if (self->mode != 0) {
        return;
    }
    if (CControllerManager_GetTopType(((u8 *) gWorld->player) + 0xe0) != 7) {
        return;
    }
    GPMenu_CCore_SwitchTab(self, 0);
}
