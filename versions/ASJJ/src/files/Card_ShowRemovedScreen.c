/* compiler: 1.2/sp2p3 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef struct {
    u16 v;
} U16One;
typedef struct {
    u8 b[6];
} B6;

extern u16 data_021392c8;
extern U16One data_02131258;
extern B6 data_0213125c;
extern u32 gRenderer;
extern u32 data_027e0004;
extern volatile u32 gScreen; // volatile: asm reloads it before every use (ldr r0,[r4])

void GXx_SetMasterBrightness_();
void Render3D_SetVramMode();
void Screen_SetVideoModeAndReset();
void Bg_SetControl();
void Bg_ClearLayerWithTile();
void Mem_Copy();
s32 Font_IsLoaded();
void Text_SetLayer();
void Text_SetFont();
s32 Text_GetString();
void Text_DrawWrapped();

/* Disables interrupts and shows on both screens the text 0xC1E "The DS Card has been removed.". */
void Card_ShowRemovedScreen(void) {
    u32 sv;
    u32 junk;
    s32 w0;
    s32 w1;
    s32 w2;
    s32 w3;
    s32 w4;
    s32 w5;
    s32 w6;
    U16One hw;
    B6 pal;
    u32 i;
    s32 res;
    s32 set;
    s32 k;

    data_021392c8                = 1;
    sv                           = *(volatile u16 *) 0x04000208 & 0xff;
    *(volatile u16 *) 0x04000208 = 0;
    GXx_SetMasterBrightness_(0x0400006c, 0);
    GXx_SetMasterBrightness_(0x0400106c, 0);
    pal           = data_0213125c;
    data_027e0004 = data_027e0004 | 0x200;
    gScreen       = 0;
    Render3D_SetVramMode(gRenderer, 4, 0);
    w4 = 0x80;
    w5 = 0x46;
    w6 = 0x78;
    w3 = 0;
    w0 = 0;
    w1 = 0;
    w2 = 0;
    for (i = 0; i < 2; i++) {
        gScreen = i;
        hw      = data_02131258;
        Screen_SetVideoModeAndReset(w0);
        *(volatile u32 *) (0x04000000 + (gScreen << 12)) &= ~0x1000;
        Bg_SetControl(w1, hw);
        Bg_ClearLayerWithTile(w2, w2);
        *(volatile u32 *) (0x04000010 + (gScreen << 12)) = 0;
        *(volatile u16 *) (0x04000050 + (gScreen << 12)) = 0;
        *(volatile u16 *) (0x05000000 + (gScreen << 10)) = 0;
        *(volatile u16 *) (0x05000002 + (gScreen << 10)) = 0xffff;
        Mem_Copy(0x05000000 + (gScreen << 10), &pal, 6);
        set = 3;
        for (k = 0; k < 9; k++) {  // first font set that is loaded
            if (Font_IsLoaded(k, 1) != 0) {
                set = k;
                break;
            }
        }
        if (Font_IsLoaded(set, 1) != 0) {
            Text_SetLayer(hw);
            Text_SetFont(set, w3, -1);
            res = Text_GetString(0xc1e);
            Text_DrawWrapped(1, w4, w5, w6, res, 1);
        }
    }
    junk                         = *(volatile u16 *) 0x04000208; // volatile: hardware IME register, asm has a dead read
    *(volatile u16 *) 0x04000208 = sv;
}
