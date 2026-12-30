/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v[4];
} Q4;

s32 CActorHero_GetSkinTone(s32 p);
void Palette_QueueObjFile(u16 a, s32 b, s32 c);
extern Q4 data_ov003_021508fc;
extern Q4 data_ov003_0215091c;
extern Q4 data_ov003_02150904;
extern Q4 data_ov003_02150924;
extern Q4 data_ov003_02150914;
extern Q4 data_ov003_0215090c;

/* Loads the three palettes of the face icons according to the gender and skin tone of the displayed Sim. */
void CCreateASim_Face_LoadPalettes(CCreateASim_Face *self) {
    Q4 files[6];
    u16 *fileRows[6];
    u16 **row;
    u8 *menu;
    s32 skinTone;

    files[0]    = data_ov003_021508fc;
    files[1]    = data_ov003_0215091c;
    files[2]    = data_ov003_02150904;
    files[3]    = data_ov003_02150924;
    files[4]    = data_ov003_02150914;
    files[5]    = data_ov003_0215090c;
    fileRows[0] = files[0].v;
    fileRows[1] = files[1].v;
    fileRows[2] = files[2].v;
    fileRows[3] = files[3].v;
    fileRows[4] = files[4].v;
    fileRows[5] = files[5].v;

    menu     = self->menu;
    skinTone = CActorHero_GetSkinTone(*(s32 *) (menu + *(u16 *) (menu + 0x76) * 4 + 0x48));
    menu     = self->menu;
    row      = fileRows;
    if (*(u16 *) (menu + 0x76) == 1) {
        row = &fileRows[3];
    }
    Palette_QueueObjFile(row[0][skinTone], 0x10, 0x10);
    Palette_QueueObjFile(row[1][skinTone], 0x20, 0x10);
    Palette_QueueObjFile(row[2][skinTone], 0x30, 0x10);
}
