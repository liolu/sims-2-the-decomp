/* compiler: 1.2/sp2p3 */
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct S {
    s32 f0;
    u16 h4;
    u16 h6;
    u16 h8;
    u8 pad[0x62];
    u16 h6c;
    u16 h6e;
    u16 h70;
    u16 pad72;
    s32 f74;
    s32 f78;
    s32 f7c;
    s32 f80;
    s32 f84;
    u8 pad88[0x10];
    u8 b98;
} S;
void *Mem_New();
void *Mem_NewArray();
void Mem_Set();
void ModelRes_LoadPaletteData();
extern S *gArcadePie;
extern void *gArcadePieImage;
extern char data_02124b90;
extern u8 *gState;

/* Starts Pie Factory on machine arg0; non-zero isDemo means a demo played by the machine. Begins with 3 trays at
 * level 0 and reads the record from State+0x469C. */
void ArcadePie_Enter(s32 arg0, u8 isDemo) {
    u8 i;
    s32 zero;
    gArcadePie = Mem_New(0x9c, 3, 4);
    Mem_Set(gArcadePie, 0, 0x9c);
    gArcadePieImage = Mem_NewArray(0x1000, 3, 4);
    Mem_Set(gArcadePieImage, 0, 0x1000);
    gArcadePie->f0 = arg0;
    ModelRes_LoadPaletteData((u8 *) gArcadePie->f0 + 0x1a4, 1, &data_02124b90, 8, 0, 0);
    gArcadePie->b98 = isDemo;
    gArcadePie->f84 = *(s32 *) (gState + 0x4000 + 0x69c);
    zero            = 0;
    gArcadePie->f74 = zero;
    gArcadePie->h70 = 3;
    gArcadePie->h6c = 0x40;
    gArcadePie->h6e = zero;
    gArcadePie->f78 = zero;
    gArcadePie->h6  = zero;
    gArcadePie->h8  = (gArcadePie->f80 + 1) * 5;
    gArcadePie->f7c = 0xf;
    for (i = 0; i < 0x10; i++) {
        ((u8 *) gArcadePie + i * 6)[0xe] = zero;
    }
    gArcadePie->f80 = zero;
    gArcadePie->f7c = 0x1e;
    gArcadePie->h4  = 0x38;
}
