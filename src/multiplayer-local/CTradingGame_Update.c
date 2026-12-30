/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gState;
extern u8 *gGame;
extern u8 *gStylus;
extern u8 data_02127a08[];

s32 Game_ShowPopup(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 WH_GetLinkLevel(void);
void CActorSprite_SetFrame(u8 *a, s32 b);
void CTradingGame_UpdateChooseType(u8 *a);
void CTradingGame_UpdateChooseSong(u8 *a);
void CTradingGame_UpdateChoosePainting(u8 *a);
void Game_OpenMenu(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 CTradingGame_TransferChunk(u8 *a);
void CTradingGame_UpdateSendSong(u8 *a);
void CTradingGame_UpdateReceive(u8 *a);
void CTradingGame_UpdateSavePainting(u8 *a);
void CTradingGame_UpdateSaveSong(u8 *a);
void WirelessSession_Close(void);
void Sound_Play(s32 a);

static inline s32 hit(u8 *q) {
    u16 y  = *(u16 *) (q + 0x2c);
    u16 rh = *(u16 *) (data_02127a08 + 6);
    u16 rw = *(u16 *) (data_02127a08 + 4);
    u16 ry = *(u16 *) (data_02127a08 + 2);
    u16 rx = *(u16 *) (data_02127a08 + 0);
    u16 x  = *(u16 *) (q + 0x2a);
    if (x >= rx && x < rx + rw && y >= ry && y < ry + rh) {
        return 1;
    }
    return 0;
}

static inline void leave(void) {
    Game_OpenMenu(gGame, 0x18, 0, 0, 0, 0);
    Game_OpenMenu(gGame, 0, 1, 0, 0, 0);
    WirelessSession_Close();
}

/* Updates trading step +0x28 (0 to 8), the link signal icon, card error message 0x97E and the quit button, which
 * closes the session. */
void CTradingGame_Update(CTradingGame *self) {
    u8 popupDone;
    u8 *st;
    s32 level;
    StylusState *stylus;

    popupDone                         = ((CPopupManager *) gGame)->unk_19;
    ((CPopupManager *) gGame)->unk_19 = 0;
    if (popupDone != 0 && ((CPopupManager *) gGame)->popupId == 1) {
        if (self->cardError != 0) {
            Game_ShowPopup(gGame, 0x97e, 0x97c, 0, 3, 1);
            return;
        }
        *(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x428) = 5;
    }
    self->linkCheckTimer += 1;
    if (self->linkCheckTimer >= 0x14) {
        self->linkCheckTimer = 0;
        level                = WH_GetLinkLevel();
        if (level != self->linkLevel) {
            self->linkLevel = level;
            CActorSprite_SetFrame(self->linkIconSprite, (u8) (self->linkLevel + 1));
        }
    }
    switch ((u32) self->step) {
        case 0:
            CTradingGame_UpdateChooseType(((u8 *) self));
            break;
        case 1:
            CTradingGame_UpdateChooseSong(((u8 *) self));
            break;
        case 2:
            CTradingGame_UpdateChoosePainting(((u8 *) self));
            break;
        case 3:
            if (*(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x228) == 0xb) {
                Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
                Game_OpenMenu(gGame, 0x30, 1, 8, 0, 0);
            } else if (CTradingGame_TransferChunk((u8 *) &self->lastPacketSeq) == 0) {
                *(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x428) = 0xb;
            } else {
                *(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x428) = 9;
            }
            break;
        case 4:
            CTradingGame_UpdateSendSong(((u8 *) self));
            break;
        case 5:
            CTradingGame_UpdateReceive(((u8 *) self));
            break;
        case 6:
            CTradingGame_UpdateSavePainting(((u8 *) self));
            break;
        case 7:
            CTradingGame_UpdateSaveSong(((u8 *) self));
            break;
        case 8:
            st = *(u8 **) (gState + 0x4000 + 0x79c);
            if (*(s32 *) (st + 0x228) == 5) {
                leave();
            } else if (*(s32 *) (st + 0x26c) == 5) {
                *(s32 *) (st + 0x428) = 5;
            }
            break;
    }
    ((u8 *) stylus) = gStylus;
    if ((((u32) (stylus->touching << 27)) >> 31) == 0) {
        return;
    }
    if (!hit(((u8 *) stylus))) {
        return;
    }
    *(s32 *) (self->quitPressedSprite + 4) |= 1;
    *(s32 *) (self->quitSprite + 4) &= ~1;
    Sound_Play(0x160);
    leave();
}
