/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *gCardPages;
extern s32 gGame;
extern u8 data_ov008_0214b0c0;
extern u8 data_ov008_0214b0c4;
extern u8 data_ov008_0214b0c8;
extern s32 data_ov008_0214b0cc;
extern u8 gLoadSave[];
extern u8 gSaveSlots[];
extern u8 gPaintings[];
void CPopupManager_Close(s32);
void Card_CopySlotAsync(u8 *, s32, s32, s32, void (*)(void));
s32 Card_WritePage(s32, s32, s32, s32, u8 *, void (*)(void));
void Card_DeletePage(s32, s32, s32, s32, void (*)(void));
void ILoadSaveMenu_WriteNextPage(void);

/* Write-complete callback: copies the other pages of the old slot, or writes and deletes the six modified
 * paintings (0x302 bytes each), then closes the popup. */
void ILoadSaveMenu_WriteNextPage(void) {
    u8 *p;
    u8 *painting;
    s32 paintingIndex;
    s32 pageIndex;
    u8 *pageData;

    if (gCardPages[4] == 0) {
        data_ov008_0214b0c8 = 1;
        CPopupManager_Close(gGame);
        return;
    }
    if (data_ov008_0214b0c0 != 0) {
        data_ov008_0214b0cc = data_ov008_0214b0cc + 1;
        if (data_ov008_0214b0cc < 4) {
            Card_CopySlotAsync(gCardPages, data_ov008_0214b0cc, *(s32 *) (gLoadSave + 0x9C), *(s32 *) (gLoadSave + 0xA4),
                               ILoadSaveMenu_WriteNextPage);
            return;
        }
        {
            u8 *isNewSlot = &data_ov008_0214b0c4;
            if (*isNewSlot != 0) {
                data_ov008_0214b0c0 = 0;
                *isNewSlot          = 0;
                data_ov008_0214b0cc = 0;
                ILoadSaveMenu_WriteNextPage();
                return;
            }
        }
        *(s32 *) (gLoadSave + 0x9C) = *(s32 *) (gLoadSave + 0xA4);
        *(s32 *) (gLoadSave + 0x00) = (s32) (gSaveSlots + *(s32 *) (gLoadSave + 0x9C) * 0x30);
        CPopupManager_Close(gGame);
        return;
    }
    paintingIndex = data_ov008_0214b0cc;
    if (paintingIndex < 6) {
        painting = gPaintings + paintingIndex * 0x302;
        do {
            if (painting[0x300] & 2) {
                painting = gPaintings + paintingIndex * 0x302;
                painting[0x300] &= ~2;
                pageIndex = data_ov008_0214b0cc;
                pageData  = gPaintings + pageIndex * 0x302;
                if (pageData[0x300] & 1) {
                    Card_WritePage((s32) * (u8 *volatile *) &gCardPages, 1, *(s32 *) (gLoadSave + 0xA4), pageIndex, pageData,
                                   ILoadSaveMenu_WriteNextPage);
                } else {
                    Card_DeletePage((s32) * (u8 *volatile *) &gCardPages, 1, *(s32 *) (gLoadSave + 0xA4), pageIndex,
                                    ILoadSaveMenu_WriteNextPage);
                }
                data_ov008_0214b0cc = data_ov008_0214b0cc + 1;
                return;
            }
            painting            = painting + 0x302;
            paintingIndex       = data_ov008_0214b0cc + 1;
            data_ov008_0214b0cc = paintingIndex;
        } while (paintingIndex < 6);
    }
    *(s32 *) (gLoadSave + 0x9C) = *(s32 *) (gLoadSave + 0xA4);
    *(s32 *) (gLoadSave + 0x00) = (s32) (gSaveSlots + *(s32 *) (gLoadSave + 0x9C) * 0x30);
    CPopupManager_Close(gGame);
}
