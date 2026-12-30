/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CActorSprite_GetAnchorPoint(void *, s32, s8 *);
void CMooGooMonkey_SetCardSprite(void *, void *, s32);

/* Hooks the played card onto the carrier (+0x1B4): player = player, cell = hand slot; puts it at the height of the
 * monkeys' cards and shows it. */
void CMooGooMonkey_AttachCardToMover(CMooGooMonkey *self, s32 player, s32 cell) {
    s32 anchor[13];
    u8 *card;
    s32 playerOffset;
    u8 *handCards;
    u8 *subSprite;
    s32 anchorX;
    s32 fixedX;
    s32 offsetX;
    s32 tmp;

    playerOffset = player * 0x28;
    card         = *(u8 **) ((u8 *) self + playerOffset + cell * 4 + 0x13c);
    CActorSprite_GetAnchorPoint(self->cardMover, 0, (s8 *) anchor);

    tmp                         = 0x58000;
    anchor[1]                   = tmp;
    anchor[7]                   = tmp;
    *(s32 *) (card + 0x54)      = tmp;
    anchor[2]                   = tmp;
    anchor[8]                   = tmp;
    subSprite                   = *(u8 **) (card + 0x74);
    *(s32 *) (subSprite + 0x54) = tmp;

    anchorX    = *(s8 *) anchor;
    handCards  = (u8 *) self + 0x154 + playerOffset;
    offsetX    = anchorX + 8;
    fixedX     = offsetX << 12;
    anchor[4]  = fixedX;
    anchor[11] = fixedX;

    tmp                    = self->cardMover->posX + fixedX;
    anchor[3]              = tmp;
    anchor[9]              = tmp;
    *(s32 *) (card + 0x50) = tmp;
    anchor[6]              = fixedX;
    anchor[12]             = fixedX;

    fixedX                      = self->cardMover->posX + fixedX;
    anchor[5]                   = fixedX;
    anchor[10]                  = fixedX;
    subSprite                   = *(u8 **) (card + 0x74);
    *(s32 *) (subSprite + 0x50) = fixedX;

    *(s32 *) (card + 0x14)      = (*(s32 *) (card + 0x14) & ~0xc00) | 0x400;
    subSprite                   = *(u8 **) (card + 0x74);
    *(s32 *) (subSprite + 0x14) = *(s32 *) (subSprite + 0x14) & ~0xc00;

    CMooGooMonkey_SetCardSprite(self, card, handCards[cell]);

    *(s32 *) (card + 4) |= 1;
    if (handCards[cell] < 0x30) {
        subSprite = *(u8 **) (card + 0x74);
        *(s32 *) (subSprite + 4) |= 1;
    }
}
