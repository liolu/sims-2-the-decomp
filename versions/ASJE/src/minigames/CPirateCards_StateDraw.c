/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef void (*Fn)(void);
extern u8 *gPirateCards;
extern Fn gPirateDrawFuncs[];
void CPirateCards_UpdateDraw(u8 *, u8 *);
void CPirateCards_UpdateWirelessDraw(u8 *);

/* State 0: the active player draws; calls the local, network or opponent version (table gPirateDrawFuncs indexed
 * by +0x2F2). */
void CPirateCards_StateDraw(void) {
    u8 *game = gPirateCards;
    if (game[0x2f4] == 0) {
        if (game[0x2f1] == 0) {
            CPirateCards_UpdateDraw(game, game + 0xc0);
            return;
        }
        gPirateDrawFuncs[game[0x2f2]]();
        return;
    }
    if ((game[0x2f1] == 0 && game[0x2f4] == 1) || (game[0x2f1] == 1 && game[0x2f4] == 2)) {
        CPirateCards_UpdateWirelessDraw(game);
    }
}
