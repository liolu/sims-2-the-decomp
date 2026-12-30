/* compiler: 1.2/sp2p3 */
#include "game.h"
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

struct Spr {
    u8 pad[4];
    u32 flags;
    u8 pad8[0x48];
    Fx32 x;
    Fx32 y;
};

struct Str {
    char *s;
};

struct O {
    u8 pad0[0x2cc];
    s32 f2cc;
    s32 f2d0;
    u8 pad2d4[8];
    s32 f2dc;
    s32 f2e0;
    s32 f2e4;
    s32 f2e8;
    u8 pad2ec[3];
    u8 f2ef;
    u8 f2f0;
    u8 f2f1;
    u8 f2f2;
    u8 pad2f3;
    u8 f2f4;
    u8 pad2f5[6];
    u8 f2fb;
    u8 f2fc[8];
    u8 pad304;
    u8 f305;
    u8 pad306[2];
    char s308[0x18];
    char s320[0x18];
    s32 f338[5];
    s32 f34c;
    Spr *s350;
    Spr *s354;
    Spr *s358;
    Spr *s35c;
    Spr *s360;
    u8 pad364[4];
    Spr *s368;
    Spr *s36c;
    Spr *s370;
    Spr *s374;
    Spr *s378;
    Spr *s37c;
    u8 pad380[4];
    s32 f384[8];
    s32 f3a4;
    s32 f3a8;
    Spr *s3ac;
    Spr *s3b0;
    Spr *s3b4;
    Spr *s3b8;
    Spr *s3bc;
    Spr *s3c0;
    Spr *s3c4;
    Spr *s3c8;
    s32 f3cc;
    s32 f3d0;
};

extern "C" {
void Sound_StopAll(void);
void Music_Play(s32);
void CPirateCards_BuildDeck(O *);
void CPirateCards_InitHands(O *);
void CPirateCards_ShuffleDeck(O *);
void CPirateCards_DealHands(O *);
void Text_SetFont(s32, s32, s32);
void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, s32);
void CActorSprite_PlayAnimScript(Spr *, u16, s32);
void strcpy(char *, const char *);
char *Text_GetString(s32);
Spr *CActorSprite_CreateText(Str *);
int sprintf(char *, const char *, ...);
void CActorSprite_CenterTextAt(Spr *, s32, s32);
s32 WH_GetLinkLevel(void);
void CActorSprite_SetFrame(Spr *, u8);
void CActorSprite_SetText(Spr *, char *);
extern s32 gScreen;
extern GameState *gState;
extern u16 data_02117194;
extern s32 gPirateStatusTexts[];
extern u8 data_0212f458[];
extern u8 data_0212f460[];
extern u8 data_0212f3e8[];
extern u8 data_0212f438[];
extern u8 data_0212f400[];
extern u8 data_0212f420[];
extern u8 data_0212f410[];
extern u8 data_0212f408[];
extern u8 data_0212f3f8[];
extern u8 data_0212f3f0[];
extern u8 data_0212f418[];
extern u8 data_021171a0[];
extern char data_0212f4b8[];

/* Prepares the game: music 0x28, deck, hands, scores at 0, then all sprites and texts (scores, names, treasure
 * chest, instruction, wireless signal). */
void CPirateCards_InitGame(O *self) {
    Str t0;
    Str t1;
    Str t2;
    Str t3;
    Str t4;
    Str t5;
    char buf[0x1c];
    void *sprite;
    u8 i;

    self->f3a4 = 0;
    Sound_StopAll();
    Music_Play(0x28);
    CPirateCards_BuildDeck(self);
    CPirateCards_InitHands(self);
    CPirateCards_ShuffleDeck(self);
    self->f2ef = 2;
    CPirateCards_DealHands(self);
    self->f2dc = -1;
    self->f2f0 = 7;
    self->f2fb = 0;
    self->f2e0 = -1;
    self->f2cc = 0;
    self->f2d0 = 0;
    self->f2e4 = 0;
    self->f2f1 = 0;
    self->f305 = 0;
    self->f2e8 = 10;
    for (i = 0; i < 8; i++) {
        self->f2fc[i] = 0;
    }
    Text_SetFont(3, 0, 0);

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s370 = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->s370, 1);
    CActorSprite_SetResource(self->s370, data_0212f458);
    CActorSprite_SetPriority(self->s370, 1);
    self->s370->flags |= 0x10;
    self->s370->flags &= ~1;
    CActorSprite_PlayAnimScript(self->s370, data_02117194, 0);
    self->s370->x = Fx32(0x19000);
    self->s370->y = Fx32(0x5000);

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s374 = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->s374, 1);
    CActorSprite_SetResource(self->s374, data_0212f460);
    CActorSprite_SetPriority(self->s374, 1);
    self->s374->x = Fx32(0x6c000);
    self->s374->y = Fx32(0x5000);

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s37c = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->s37c, 4);
    CActorSprite_SetResource(self->s37c, data_0212f3e8);
    CActorSprite_SetPriority(self->s37c, 1);
    self->s37c->x = Fx32(0x9a000);
    self->s37c->y = Fx32(0x3000);

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s378 = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->s378, 3);
    CActorSprite_SetResource(self->s378, data_0212f438);
    CActorSprite_SetPriority(self->s378, 1);
    self->s378->x = Fx32(0x9a000);
    self->s378->y = Fx32(0x3000);

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s3bc = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->s3bc, 4);
    CActorSprite_SetResource(self->s3bc, data_0212f400);
    CActorSprite_SetPriority(self->s3bc, 0);
    self->s3bc->x = Fx32(0x5d000);
    self->s3bc->y = Fx32(0x5d000);

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s3c0 = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->s3c0, 3);
    CActorSprite_SetResource(self->s3c0, data_0212f420);
    CActorSprite_SetPriority(self->s3c0, 0);
    self->s3c0->x = Fx32(0x5d000);
    self->s3c0->y = Fx32(0x5d000);

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s3c4 = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->s3c4, 4);
    CActorSprite_SetResource(self->s3c4, data_0212f410);
    CActorSprite_SetPriority(self->s3c4, 0);
    self->s3c4->x = Fx32(0xa3000);
    self->s3c4->y = Fx32(0x5d000);

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s3c8 = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->s3c8, 3);
    CActorSprite_SetResource(self->s3c8, data_0212f408);
    CActorSprite_SetPriority(self->s3c8, 0);
    self->s3c8->x = Fx32(0xa3000);
    self->s3c8->y = Fx32(0x5d000);

    self->s3bc->flags &= ~1;
    self->s3c0->flags &= ~1;
    self->s3c4->flags &= ~1;
    self->s3c8->flags &= ~1;

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s3b4 = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->s3b4, 4);
    CActorSprite_SetResource(self->s3b4, data_0212f3f8);
    CActorSprite_SetPriority(self->s3b4, 1);
    self->s3b4->x = Fx32(0x9a000);
    self->s3b4->y = Fx32(0x24000);

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s3b0 = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->s3b0, 3);
    CActorSprite_SetResource(self->s3b0, data_0212f3f0);
    CActorSprite_SetPriority(self->s3b0, 1);
    self->s3b0->x = Fx32(0x9a000);
    self->s3b0->y = Fx32(0x24000);

    self->f3a8 = 0;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    for (i = 0; i < 8; i++) {
        ((u32 *) (0x5000200 + gScreen * 0x400))[i] = ((u32 *) (0x5000000 + gScreen * 0x400))[i];
    }
    Text_SetFont(3, 0, 0);
    self->f34c = 0;
    for (i = 0; i < 8; i++) {
        self->f384[i] = 0;
    }
    strcpy(self->s308, ((char *) gState) + 0x53);
    strcpy(self->s320, Text_GetString(0x16e));
    Text_SetFont(0, 0, 0);

    strcpy(buf, self->s308);
    t0.s       = buf;
    self->s350 = CActorSprite_CreateText(&t0);
    CActorSprite_SetPriority(self->s350, 1);
    strcpy(buf, self->s320);
    t1.s       = buf;
    self->s354 = CActorSprite_CreateText(&t1);
    CActorSprite_SetPriority(self->s354, 1);
    Text_SetFont(3, 0, 0);
    sprintf(buf, data_0212f4b8, self->f2cc);
    t2.s       = buf;
    self->s358 = CActorSprite_CreateText(&t2);
    CActorSprite_SetPriority(self->s358, 1);
    sprintf(buf, data_0212f4b8, self->f2d0);
    t3.s       = buf;
    self->s35c = CActorSprite_CreateText(&t3);
    CActorSprite_SetPriority(self->s35c, 1);
    sprintf(buf, data_0212f4b8, self->f2e4);
    t4.s       = buf;
    self->s368 = CActorSprite_CreateText(&t4);
    sprintf(buf, Text_GetString(0x689));
    t5.s       = buf;
    self->s360 = CActorSprite_CreateText(&t5);
    CActorSprite_SetPriority(self->s360, 1);

    self->s350->x = Fx32(0xa000);
    self->s350->y = Fx32(0x3000);
    self->s354->x = Fx32(0x8c000);
    self->s354->y = Fx32(0x3000);
    self->s358->x = Fx32(0x53000);
    self->s358->y = Fx32(0x3000);
    self->s35c->x = Fx32(0xd3000);
    self->s35c->y = Fx32(0x3000);
    self->s368->x = Fx32(0x78000);
    self->s368->y = Fx32(0xaa000);
    self->s360->x = Fx32(0x80000);
    self->s360->y = Fx32(0x16000);
    CActorSprite_CenterTextAt(self->s360, 0x80, 0x16);

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s36c = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->s36c, 3);
    CActorSprite_SetResource(self->s36c, data_0212f418);
    self->s36c->flags |= 0x10;
    CActorSprite_SetPriority(self->s36c, 1);
    self->s36c->x = Fx32(0x5a000);
    self->s36c->y = Fx32(0x8c000);

    if (self->f2f4 != 0) {
        self->f3d0 = 0;
        sprite     = Mem_New(0x74, 0, 4);
        if (sprite != NULL) {
            sprite = CActorSprite_CtorAlloc(sprite, 0);
        }
        self->s3b8 = (Spr *) sprite;
        CActorSprite_SetPaletteSlot(self->s3b8, 7);
        CActorSprite_SetResource(self->s3b8, data_021171a0);
        self->s3b8->flags |= 0x10;
        CActorSprite_SetPriority(self->s3b8, 1);
        self->s3b8->x = Fx32(0);
        self->s3b8->y = Fx32(0xb1000);
        self->f3cc    = 0;
        self->f3cc++;
        self->f3cc = 0;
        self->f3d0 = WH_GetLinkLevel();
        CActorSprite_SetFrame(self->s3b8, self->f3d0 + 1);
    } else {
        self->s3b8 = 0;
    }

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s3ac = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->s3ac, 1);
    CActorSprite_SetResource(self->s3ac, data_0212f460);
    CActorSprite_SetPriority(self->s3ac, 1);
    self->s3ac->flags &= ~1;
    for (i = 0; i < 5; i++) {
        self->f338[i] = 0;
    }

    if ((self->f2f1 == 1 && self->f2f4 == 1) || (self->f2f1 == 0 && self->f2f4 == 2)) {
        CActorSprite_SetText(self->s360, Text_GetString(gPirateStatusTexts[9]));
    } else if (self->f2f1 == 0 || self->f2f2 == 1) {
        CActorSprite_SetText(self->s360, Text_GetString(gPirateStatusTexts[self->f2f0]));
    }
    CActorSprite_CenterTextAt(self->s360, 0x80, 0x16);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}
}
