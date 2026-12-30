/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 gGame[];
extern u8 gScriptPopupTexts[];
s32 Game_ShowPopup(u8 *a, u32 b, u32 c, u32 d, u32 e, u32 f);

/* Script command 0x45: shows message p0 of the gScriptPopupTexts table (pairs of text ids), p1 is the script run
 * on close, p2 delays the display. */
s32 Script_OpShowPopup(s32 context, u8 *params) {
    u32 *textPair;
    u8 *game;
    u32 titleText;
    u32 k;
    textPair               = (u32 *) (gScriptPopupTexts + params[0] * 8);
    (*(u8 **) gGame)[0x18] = params[1];
    if (params[2] != 0) {
        titleText               = textPair[1];
        game                    = *(u8 **) gGame;
        *(u32 *) (game + 0xe38) = textPair[0];
        *(u32 *) (game + 0xe3c) = titleText;
        game[0xe40]             = 0;
        return 0;
    }
    return Game_ShowPopup(*(u8 **) gGame, textPair[0], textPair[1], 0, 0, 1);
}
