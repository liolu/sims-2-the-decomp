/* compiler: 1.2/sp2p3 */

typedef signed char s8;
typedef long s32;
typedef s32 M2C_UNK;
M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);
void *Mem_NewArray(M2C_UNK, M2C_UNK, M2C_UNK);
void *Mem_New(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK ArcadeArmada_StartWave();
M2C_UNK ModelRes_LoadPaletteData(s32, M2C_UNK, M2C_UNK *, M2C_UNK, s32, s32);
extern M2C_UNK data_0212434c;
extern void *gArcadeArmada;
extern void *gArcadeArmadaImage;

/* Starts Space Armada on arcade machine machine: allocates the 0xDC-byte state and the 0x1000-byte image (128x128,
 * 2 bits), loads the palette and launches the first wave. */
void ArcadeArmada_Enter(s32 machine) {
    s32 shotIndex;
    s32 shotOffset;
    void *newObject;
    void *temp_r0_2;
    newObject     = Mem_New(0xDC, 3, 4);
    gArcadeArmada = newObject;
    Mem_Set(newObject, 0, 0xDC);
    temp_r0_2          = Mem_NewArray(0x1000, 3, 4);
    gArcadeArmadaImage = temp_r0_2;
    Mem_Set(temp_r0_2, 0, 0x1000);
    *((s32 *) (((s8 *) gArcadeArmada) + 0xA8)) = machine;
    ModelRes_LoadPaletteData((*((s32 *) (((s8 *) gArcadeArmada) + 0xA8))) + 0x1A4, 1, &data_0212434c, 8, 0, 0);
    *((s8 *) (((s8 *) gArcadeArmada) + 0xC0)) = 2;
    *((s8 *) (((s8 *) gArcadeArmada) + 0xA6)) = 4;
    ArcadeArmada_StartWave();
    *((s8 *) (((s8 *) gArcadeArmada) + 0x72)) = 5;
    shotIndex                                 = 0;
    shotOffset                                = 0;
    do {
        shotIndex += 1;
        *((s8 *) (((s8 *) (gArcadeArmada + shotOffset)) + 0x76)) = 4;
        shotOffset += 3;
    } while (shotIndex < 0x10);
}
