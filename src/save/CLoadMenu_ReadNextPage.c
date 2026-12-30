/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x9c];
    s32 fa4;
} G;
typedef struct {
    u8 buf[0x300];
    u8 f300;
    u8 f301;
} Ent;

s32 Card_IsPageDataUnchanged(s32, s32, s32, s32, s32);
s32 Card_HasPage(s32, s32, s32, s32);
void Card_ReadPagePart(s32, s32, s32, s32, Ent *, s32, s32, void (*)(void));
void CPopupManager_Close(s32);
extern s32 gGame;
extern G gLoadSave;
extern s32 gCardPages;
extern Ent gPaintings[];
extern s8 data_ov008_0214b208;
extern s32 data_ov008_0214b20c;

/* End of read callback: checks the game page, then reads one by one the six painted pictures (gPaintings, 0x302
 * bytes); reports an error if needed. */
void CLoadMenu_ReadNextPage(void) {
    if (data_ov008_0214b20c == 0) {
        if (Card_IsPageDataUnchanged(gCardPages, 0, gLoadSave.fa4, 0, gLoadSave.f4) == 0) {
            data_ov008_0214b208 = 1;
            CPopupManager_Close(gGame);
            return;
        }
    }
    while (data_ov008_0214b20c < 6) {
        if (Card_HasPage(gCardPages, 1, gLoadSave.fa4, data_ov008_0214b20c) != 0) {
            Card_ReadPagePart(gCardPages, 1, gLoadSave.fa4, data_ov008_0214b20c, &gPaintings[data_ov008_0214b20c], 0x302, 0,
                              CLoadMenu_ReadNextPage);
            data_ov008_0214b20c++;
            return;
        }
        gPaintings[data_ov008_0214b20c].f300 = 0;
        data_ov008_0214b20c++;
    }
    CPopupManager_Close(gGame);
}
