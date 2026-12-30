/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gStylus;

typedef enum {
    K6C = 0x6C000
} E6C;
typedef enum {
    K50 = 0x5000
} E50;
typedef enum {
    K28 = 0x28000
} E28;
typedef enum {
    K30 = 0x30000
} E30;
typedef enum {
    KD0 = 0xD0000
} ED0;
extern s32 CPirateCards_DrawCard(u8 *, u8 *, u8 *, s32, s32);
extern void CPirateCards_RefreshDiscardPile(u8 *);

/* Stylus draw: a touch on the deck or discard pile puts a card into hand hand and starts the animation (state 8,
 * 10 frames). */
void CPirateCards_UpdateDraw(CPirateCards *self, u8 *hand) {
    volatile s32 fr[25];
    StylusState *dp;
    s8 freeSlot;
    u8 i;
    s32 touchX;
    s32 w;
    u16 touchY;
    E6C a6;
    E50 a5;
    E28 a2;
    E30 a3;
    ED0 ad;
    s32 b;
    s32 *ent;

    ((u8 *) dp) = gStylus;
    if (((u32) (dp->touching << 27) >> 31) == 0) {
        return;
    }
    if (self->messageShown != 0) {
        return;
    }
    touchX   = dp->x;
    touchY   = dp->y;
    freeSlot = -1;
    for (i = 0; i < 10; i++) {
        if (*(s32 *) (hand + i * 20) == 0) {
            freeSlot = i;
            break;
        }
    }
    touchX = touchX << 12;
    a6     = K6C;
    fr[0]  = a6;
    fr[12] = a6;
    if (touchX >= a6) {
        w      = touchY << 12;
        a5     = K50;
        fr[1]  = a5;
        fr[13] = a5;
        if (w >= a5) {
            a2     = K28;
            b      = a2 + 0x6C000;
            fr[3]  = a2;
            fr[20] = a2;
            fr[2]  = b;
            fr[14] = b;
            if (touchX <= b) {
                a3     = K30;
                b      = a3 + 0x5000;
                fr[5]  = a3;
                fr[21] = a3;
                fr[4]  = b;
                fr[15] = b;
                if (w <= b) {
                    if (CPirateCards_DrawCard(((u8 *) self), ((u8 *) self) + 0x24, hand, 1, 1) != 0) {
                        self->phase        = 8;
                        self->plankIsGhost = 0;
                        self->animTimer    = 10;
                        self->drawSlot     = freeSlot;
                        ent                = *(s32 **) (hand + self->drawSlot * 20 + 4);
                        ent[1]             = ent[1] & ~1;
                    }
                }
            }
        }
    }
    ad     = KD0;
    fr[6]  = ad;
    fr[16] = ad;
    if (touchX < ad) {
        return;
    }
    w      = touchY << 12;
    a5     = K50;
    fr[7]  = a5;
    fr[17] = a5;
    if (w < a5) {
        return;
    }
    a2     = K28;
    b      = a2 + 0xD0000;
    fr[9]  = a2;
    fr[22] = a2;
    fr[8]  = b;
    fr[18] = b;
    if (touchX > b) {
        return;
    }
    a3     = K30;
    b      = a3 + 0x5000;
    fr[11] = a3;
    fr[23] = a3;
    fr[10] = b;
    fr[19] = b;
    if (w > b) {
        return;
    }
    if (CPirateCards_DrawCard(((u8 *) self), ((u8 *) self) + 0x58, hand, 1, 0) == 0) {
        return;
    }
    CPirateCards_RefreshDiscardPile(((u8 *) self));
    self->plankIsGhost = 1;
    self->phase        = 8;
    self->animTimer    = 10;
    self->drawSlot     = freeSlot;
    ent                = *(s32 **) (hand + self->drawSlot * 20 + 4);
    ent[1]             = ent[1] & ~1;
}
