/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void *Mem_New(s32 a, s32 b, s32 c);
void *Mem_NewArray(s32 a, s32 b, s32 c);
void Mem_Set(void *a, s32 b, s32 c);
void ModelRes_LoadPaletteData(s32 a, s32 b, void *c, s32 d, s32 e, s32 f);

extern u8 data_021249e4;
extern u8 *gArcadeBaseball;
extern void *gArcadeBaseballImage;

typedef enum {
    ZZ = 0
} EZ;
typedef enum {
    C40 = 0x40,
    C64 = 0x64,
    C80 = 0x80
} EC;

/* Starts the Baseball arcade machine on machine: allocates the 0x54-byte state and the image, ball at (10, 100),
 * gauge at zero and rising. */
void ArcadeBaseball_Enter(s32 machine) {
    volatile s32 fr[16];
    EZ z;
    EC a, b, c;

    gArcadeBaseball = (u8 *) Mem_New(0x54, 3, 4);
    Mem_Set(gArcadeBaseball, 0, 0x54);
    gArcadeBaseballImage = Mem_NewArray(0x1000, 3, 4);
    Mem_Set(gArcadeBaseballImage, 0, 0x1000);
    *(s32 *) gArcadeBaseball = machine;
    ModelRes_LoadPaletteData(*(s32 *) gArcadeBaseball + 0x1A4, 1, &data_021249e4, 8, 0, 0);
    z                                 = ZZ;
    fr[0]                             = z;
    fr[8]                             = z;
    *(s32 *) (gArcadeBaseball + 4)    = z;
    fr[1]                             = z;
    fr[9]                             = z;
    *(s32 *) (gArcadeBaseball + 8)    = z;
    *(s32 *) (gArcadeBaseball + 0x2C) = C40;
    *(s32 *) (gArcadeBaseball + 0x30) = C64;
    *(s32 *) (gArcadeBaseball + 0x34) = C40;
    *(s32 *) (gArcadeBaseball + 0x38) = C80;
    *(s32 *) (gArcadeBaseball + 0x3C) = C64;
    *(s32 *) (gArcadeBaseball + 0x40) = C80;
    fr[2]                             = 0xA000;
    fr[10]                            = 0xA000;
    *(s32 *) (gArcadeBaseball + 0xC)  = 0xA000;
    fr[3]                             = 0x64000;
    fr[11]                            = 0x64000;
    *(s32 *) (gArcadeBaseball + 0x10) = 0x64000;
    fr[4]                             = z;
    fr[12]                            = z;
    *(s32 *) (gArcadeBaseball + 0x14) = z;
    fr[5]                             = z;
    fr[13]                            = z;
    *(s32 *) (gArcadeBaseball + 0x18) = z;
    gArcadeBaseball[0x1C]             = 0;
    fr[6]                             = z;
    fr[14]                            = z;
    *(s32 *) (gArcadeBaseball + 0x20) = z;
    gArcadeBaseball[0x28]             = 0;
    gArcadeBaseball[0x29]             = 1;
    fr[7]                             = z;
    fr[15]                            = z;
    *(s32 *) (gArcadeBaseball + 0x24) = z;
}
