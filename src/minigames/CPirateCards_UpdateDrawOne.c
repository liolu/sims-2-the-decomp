/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern u8 data_0212f960;
extern u8 data_021177c4;
void *Mem_New(s32, s32, s32);
void *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(void *, s32);
void CActorSprite_SetResource(void *, void *);
void CActorSprite_SetPriority(void *, s32);
s32 FX_Div(s32, s32);
void Sound_Play(s32);

/* Animates the drawn card (face down from the deck, face up from the discard pile) to slot +0x2E0 in 10 frames,
 * then goes to state 1. */
void CPirateCards_UpdateDrawOne(void *self) {
    volatile s32 sv[19];
    CPirateCards *game;
    u8 *r4;
    u8 *r2p;
    u8 *p;
    void *obj;
    void *vt;
    s32 x;
    s32 idx;
    s32 h;
    s32 b;
    s32 t;
    s32 tmp;
    s32 r4v;

    ((u8 *) game) = (u8 *) self;
    if (game->animTimer == 0xA) {
        r4 = (u8 *) game + 0xC0;
        if (game->curPlayer == 1) {
            r4 = (u8 *) game + 0x188;
        }
        idx = game->drawSlot;
        if (*(s32 *) (r4 + idx * 0x14 + 4) == 0) {
            goto L728c;
        }
        obj = Mem_New(0x74, 0, 4);
        if (obj != 0) {
            obj = CActorSprite_CtorAlloc(obj, 0);
        }
        game->animSprites = obj;
        if (game->plankIsGhost == 0) {
            CActorSprite_SetPaletteSlot(game->animSprites, 5);
            CActorSprite_SetResource(game->animSprites, &data_0212f960);
            sv[0]                                      = 0x6C000;
            sv[8]                                      = 0x6C000;
            *(s32 *) ((u8 *) game->animSprites + 0x50) = 0x6C000;
            sv[1]                                      = 0x5000;
            sv[9]                                      = 0x5000;
            *(s32 *) ((u8 *) game->animSprites + 0x54) = 0x5000;
        } else {
            idx = game->drawSlot;
            p   = *(u8 **) (r4 + idx * 0x14);
            h   = *(u16 *) p;
            if ((u32) h >= 9 && (u32) h <= 0x10) {
                CActorSprite_SetPaletteSlot(game->animSprites, 2);
            } else {
                CActorSprite_SetPaletteSlot(game->animSprites, 1);
            }
            idx = game->drawSlot;
            p   = *(u8 **) (r4 + idx * 0x14);
            h   = *(u16 *) p;
            CActorSprite_SetResource(game->animSprites, (u8 *) &data_021177c4 + h * 8);
            sv[2]                                      = 0xD0000;
            sv[10]                                     = 0xD0000;
            *(s32 *) ((u8 *) game->animSprites + 0x50) = 0xD0000;
            sv[3]                                      = 0x5000;
            sv[11]                                     = 0x5000;
            *(s32 *) ((u8 *) game->animSprites + 0x54) = 0x5000;
        }
        b = game->messageOnTop;
        if (b == 0) {
            CActorSprite_SetPriority(game->animSprites, 0);
        } else {
            CActorSprite_SetPriority(game->animSprites, 1);
        }
        idx                                        = game->drawSlot;
        p                                          = r4 + idx * 0x14;
        tmp                                        = game->animTimer;
        x                                          = tmp << 12;
        r4                                         = (u8 *) *(s32 *) (p + 0xC);
        sv[5]                                      = x;
        sv[16]                                     = x;
        t                                          = *(s32 *) (p + 8);
        tmp                                        = FX_Div(*(s32 *) ((u8 *) game->animSprites + 0x50) - t, x);
        sv[4]                                      = tmp;
        sv[12]                                     = tmp;
        *(s32 *) ((u8 *) game->animSprites + 0x60) = tmp;
        tmp                                        = game->animTimer;
        x                                          = tmp << 12;
        sv[7]                                      = x;
        sv[17]                                     = x;
        tmp                                        = FX_Div(*(s32 *) ((u8 *) game->animSprites + 0x54) - (s32) r4, x);
        sv[6]                                      = tmp;
        sv[13]                                     = tmp;
        *(s32 *) ((u8 *) game->animSprites + 0x64) = tmp;
    }
L728c:
    if (game->animTimer > 0) {
        obj = game->animSprites;
        if (obj != 0) {
            t                            = *(s32 *) ((u8 *) obj + 0x60);
            sv[14]                       = t;
            *(s32 *) ((u8 *) obj + 0x50) = *(s32 *) ((u8 *) obj + 0x50) - t;
            obj                          = *(void *volatile *) ((u8 *) &game->animSprites);
            t                            = *(s32 *) ((u8 *) obj + 0x64);
            sv[15]                       = t;
            *(s32 *) ((u8 *) obj + 0x54) = *(s32 *) ((u8 *) obj + 0x54) - t;
        }
        game->animTimer = game->animTimer - 1;
        return;
    }
    b   = game->curPlayer;
    r2p = (u8 *) game + 0xC0;
    if (b == 1) {
        r2p = (u8 *) game + 0x188;
    }
    idx = game->drawSlot;
    p   = *(u8 **) (r2p + idx * 0x14 + 4);
    if (p != 0) {
        *(s32 *) (p + 4) = *(s32 *) (p + 4) | 1;
    }
    obj = game->animSprites;
    if (obj != 0) {
        if (obj != 0) {
            vt = *(void **) obj;
            ((void (*)(void *))(*(void **) ((u8 *) vt + 4)))(obj);
        }
        game->animSprites = 0;
    }
    Sound_Play(0x122);
    game->phase    = 1;
    game->drawSlot = -1;
}
