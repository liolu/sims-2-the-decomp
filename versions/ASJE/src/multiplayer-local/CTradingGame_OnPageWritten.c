/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad[0xbc];
    u8 bc;
    u8 bd;
    u8 pad2[2];
    s32 c0;
    s32 c4;
    u8 pad3[4];
    u8 cc;
} Obj;

typedef struct {
    u8 pad[0xdac];
    Obj *obj;
} Game;

typedef struct {
    u8 pad[4];
    u8 b4;
} Mgr;

typedef struct {
    u8 pad[0x428];
    s32 state;
} Scr;

typedef struct {
    u8 pad[0x479c];
    Scr *scr;
} Eng;

typedef struct {
    u8 pad[0xa4];
    s32 a4;
} Cfg;

void CTradingGame_OnPageWritten(void);
s32 Card_GetPageSize(Mgr *m, s32 a, s32 flag);
void Card_WritePage(Mgr *m, s32 a, s32 b, s32 c, s32 d, void (*cb)(void));
void CPopupManager_Close(Game *g);
extern Game *gGame;
extern Cfg gLoadSave;
extern Mgr *gCardPages;
extern Eng *gState;

/* Card write callback: for a song, writes page 3 (sounds) next, then closes the message. On error, sets +0xCC and
 * sends command 5. */
void CTradingGame_OnPageWritten(void) {
    Obj *menu = gGame->obj;
    if (gCardPages->b4 == 0) {
        menu->cc           = 1;
        gState->scr->state = 5;
        CPopupManager_Close(gGame);
        return;
    }
    if (menu->bd != 0 && menu->bc != 0) {
        menu->bd = 0;
        Card_WritePage(gCardPages, 3, gLoadSave.a4, menu->c0, menu->c4 + Card_GetPageSize(gCardPages, 2, 0),
                       CTradingGame_OnPageWritten);
        return;
    }
    CPopupManager_Close(gGame);
}
