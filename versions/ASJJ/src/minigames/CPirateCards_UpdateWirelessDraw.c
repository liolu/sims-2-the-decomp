/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

u32 CPirateCards_DrawCard(void *a, void *b, void *c, s32 d, s32 e);
void CPirateCards_RefreshDiscardPile(void *a);
extern u8 *gStylus;
extern GameState *gState;

/* Network draw: on a touch on the deck (x 0x6C) or discard pile (x 0xD0), adds the card and sends command 1 with
 * the source (0 or 1). */
void CPirateCards_UpdateWirelessDraw(CPirateCards *self) {
    u8 fr[0x60];
    u8 *hand;
    StylusState *p;
    u8 *g;
    u16 touchY;
    s32 touchX;
    s32 y;
    s32 x2;
    s32 y2;

    hand = (u8 *) self + 0xC0;
    if (self->netRole == 2) {
        hand = (u8 *) self + 0x188;
    }
    ((u8 *) p) = gStylus;
    if (((u32) (p->touching << 0x1B) >> 0x1F) == 0) {
        return;
    }
    if (self->messageShown != 0) {
        return;
    }
    touchY = p->y;
    {
        enum {
            X1 = 0x6C000
        } x                  = X1;
        *(s32 *) (fr + 0x00) = x;
        *(s32 *) (fr + 0x30) = x;
        touchX               = (s32) * (u16 *) &p->x << 0xC;
        if (touchX >= x) {
            enum {
                Y1 = 0x5000
            } yy                 = Y1;
            y                    = (s32) touchY << 0xC;
            *(s32 *) (fr + 0x04) = yy;
            *(s32 *) (fr + 0x34) = yy;
            if (y >= yy) {
                enum {
                    W1 = 0x28000
                } w                  = W1;
                x2                   = w + 0x6C000;
                *(s32 *) (fr + 0x0C) = w;
                *(s32 *) (fr + 0x50) = w;
                *(s32 *) (fr + 0x08) = x2;
                *(s32 *) (fr + 0x38) = x2;
                if (touchX <= x2) {
                    enum {
                        H1 = 0x30000
                    } h                  = H1;
                    y2                   = h + 0x5000;
                    *(s32 *) (fr + 0x14) = h;
                    *(s32 *) (fr + 0x54) = h;
                    *(s32 *) (fr + 0x10) = y2;
                    *(s32 *) (fr + 0x3C) = y2;
                    if (y <= y2) {
                        if (CPirateCards_DrawCard(self, (u8 *) self + 0x24, hand, 1, 1) != 0) {
                            self->phase = 1;
                            g           = gState->wirelessSession;
                            g[0x426]    = 1;
                            g           = gState->wirelessSession;
                            g[0x42C]    = 0;
                        }
                    }
                }
            }
        }
    }
    {
        enum {
            X2 = 0xD0000
        } x                  = X2;
        *(s32 *) (fr + 0x18) = x;
        *(s32 *) (fr + 0x40) = x;
        if (touchX < x) {
            return;
        }
        {
            enum {
                Y2 = 0x5000
            } yy                 = Y2;
            y                    = (s32) touchY << 0xC;
            *(s32 *) (fr + 0x1C) = yy;
            *(s32 *) (fr + 0x44) = yy;
            if (y < yy) {
                return;
            }
            {
                enum {
                    W2 = 0x28000
                } w                  = W2;
                x2                   = w + 0xD0000;
                *(s32 *) (fr + 0x24) = w;
                *(s32 *) (fr + 0x58) = w;
                *(s32 *) (fr + 0x20) = x2;
                *(s32 *) (fr + 0x48) = x2;
                if (touchX > x2) {
                    return;
                }
                {
                    enum {
                        H2 = 0x30000
                    } h                  = H2;
                    y2                   = h + 0x5000;
                    *(s32 *) (fr + 0x2C) = h;
                    *(s32 *) (fr + 0x5C) = h;
                    *(s32 *) (fr + 0x28) = y2;
                    *(s32 *) (fr + 0x4C) = y2;
                    if (y > y2) {
                        return;
                    }
                }
            }
        }
    }
    if (CPirateCards_DrawCard(self, (u8 *) self + 0x58, hand, 1, 0) == 0) {
        return;
    }
    CPirateCards_RefreshDiscardPile(self);
    g        = gState->wirelessSession;
    g[0x426] = 1;
    g        = gState->wirelessSession;
    g[0x42C] = 1;
}
