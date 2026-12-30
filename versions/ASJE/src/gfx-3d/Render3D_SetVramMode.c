/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
#include "nds_regs.h"

void GX_SetBankForTex(s32);
void GX_SetBankForTexPltt(s32);
void GX_SetBankForBG(s32);
void GX_SetBankForOBJ(s32);
void GX_SetBankForSubBG(s32);
void GX_SetBankForSubOBJ(s32);
void NNS_GfdInitLnkTexVramManager(s32, s32, void *, s32, s32);
void NNS_GfdInitLnkPlttVramManager(s32, void *, s32, s32);
void Screen_SetVideoMode(s32, s32);
void Bg_ResetAllLayers(void);
void GX_SetBankForLCDC(s32);

/* Assigns the VRAM banks for vramLayout vramLayout: 1 to 3 = 3D with textures (384 or 256 KB), 4 = 2D only, 5 =
 * video; tex4x4Room = room for 4x4 compressed textures. */
void Render3D_SetVramMode(Renderer3D *renderer, u32 vramLayout, s32 tex4x4Room) {
    s32 texBytes;

    if (vramLayout != renderer->vramMode) {
        GX_SetBankForTex(0);
        GX_SetBankForTexPltt(0);
        GX_SetBankForBG(0);
        GX_SetBankForOBJ(0);
        GX_SetBankForSubBG(0);
        GX_SetBankForSubOBJ(0);
        switch (vramLayout) {
            case 1:
                renderer->tex4x4Size = tex4x4Room;
                NNS_GfdInitLnkTexVramManager(0x60000, renderer->tex4x4Size, (u8 *) renderer + 0x200, 0x200, 1);
                NNS_GfdInitLnkPlttVramManager(0x8000, (u8 *) renderer + 0x400, 0x200, 1);
                Screen_SetVideoMode(0, 1);
                Bg_ResetAllLayers();
                GX_SetBankForTex(0xB);
                GX_SetBankForTexPltt(0x60);
                GX_SetBankForBG(0x10);
                GX_SetBankForSubBG(4);
                GX_SetBankForSubOBJ(0x100);
                *(s32 *) REG_DISPCNT     = (*(s32 *) REG_DISPCNT & 0xFFCFFFEF) | 0x10;
                *(s32 *) REG_DISPCNT_SUB = (*(s32 *) REG_DISPCNT_SUB & 0xFFCFFFEF) | 0x10;
                break;
            case 2:
                renderer->tex4x4Size = tex4x4Room;
                NNS_GfdInitLnkTexVramManager(0x40000, renderer->tex4x4Size, (u8 *) renderer + 0x200, 0x200, 1);
                NNS_GfdInitLnkPlttVramManager(0x8000, (u8 *) renderer + 0x400, 0x200, 1);
                Screen_SetVideoMode(0, 1);
                Bg_ResetAllLayers();
                GX_SetBankForTex(3);
                GX_SetBankForTexPltt(0x60);
                GX_SetBankForBG(0x10);
                GX_SetBankForSubBG(4);
                GX_SetBankForSubOBJ(8);
                *(s32 *) REG_DISPCNT     = (*(s32 *) REG_DISPCNT & 0xFFCFFFEF) | 0x10;
                *(s32 *) REG_DISPCNT_SUB = (*(s32 *) REG_DISPCNT_SUB & 0xFFCFFFEF) | 0x10;
                break;
            case 3:
                renderer->tex4x4Size = tex4x4Room;
                NNS_GfdInitLnkTexVramManager(0x40000, renderer->tex4x4Size, (u8 *) renderer + 0x200, 0x200, 1);
                NNS_GfdInitLnkPlttVramManager(0x8000, (u8 *) renderer + 0x400, 0x200, 1);
                Screen_SetVideoMode(0, 1);
                Bg_ResetAllLayers();
                GX_SetBankForTex(3);
                GX_SetBankForTexPltt(0x60);
                GX_SetBankForOBJ(0x10);
                GX_SetBankForSubBG(4);
                GX_SetBankForSubOBJ(8);
                *(s32 *) REG_DISPCNT     = (*(s32 *) REG_DISPCNT & 0xFFCFFFEF) | 0x10;
                *(s32 *) REG_DISPCNT_SUB = (*(s32 *) REG_DISPCNT_SUB & 0xFFCFFFEF) | 0x10;
                break;
            case 4:
                Screen_SetVideoMode(0, 0);
                Bg_ResetAllLayers();
                GX_SetBankForBG(1);
                GX_SetBankForOBJ(2);
                *(s32 *) REG_DISPCNT = (*(s32 *) REG_DISPCNT & 0xFFCFFFEF) | 0x10;
                GX_SetBankForSubBG(4);
                GX_SetBankForSubOBJ(8);
                *(s32 *) REG_DISPCNT_SUB = (*(s32 *) REG_DISPCNT_SUB & 0xFFCFFFEF) | 0x10;
                break;
            case 5:
                Screen_SetVideoMode(0, 0);
                Bg_ResetAllLayers();
                GX_SetBankForLCDC(3);
                GX_SetBankForSubBG(4);
                GX_SetBankForSubOBJ(8);
                *(s32 *) REG_DISPCNT_SUB = (*(s32 *) REG_DISPCNT_SUB & 0xFFCFFFEF) | 0x10;
                break;
        }
        renderer->vramMode = vramLayout;
    } else {
        if (renderer->tex4x4Size == tex4x4Room) {
            return;
        }
        renderer->tex4x4Size = tex4x4Room;
        texBytes             = 0x60000;
        if (vramLayout == 2) {
            texBytes = 0x40000;
        }
        NNS_GfdInitLnkTexVramManager(texBytes, renderer->tex4x4Size, (u8 *) renderer + 0x200, 0x200, 1);
        NNS_GfdInitLnkPlttVramManager(0x8000, (u8 *) renderer + 0x400, 0x200, 1);
    }
}
