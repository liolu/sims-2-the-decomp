/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void CMenu_Ctor(void *, s32, s32, s32, s32);
void Mem_Set(void *, s32, s32);
extern s32 gState;
extern s32 CCreateASim_vtable;

/* Constructor of Create-a-Sim (menu 10): page is the start page (0 name, 5 tan, 6 mirror, 7 wardrobe), gender
 * taken from the save, camera positions. */
u8 *CCreateASim_Ctor(u8 *self, s32 page, s32 arg2, s32 arg3) {
    u16 heroId;
    CMenu_Ctor(self, 10, page, arg2, arg3);
    *(s32 **) self         = &CCreateASim_vtable;
    *(s32 *) (self + 0x5c) = 0;
    *(s32 *) (self + 0x60) = 0;
    *(s32 *) (self + 0x64) = 0;
    *(s32 *) (self + 0x68) = 0;
    *(s32 *) (self + 0x6c) = 0;
    *(s32 *) (self + 0x70) = 0;
    *(s32 *) (self + 0x44) = 0;
    *(s32 *) (self + 0x48) = 0;
    *(s32 *) (self + 0x4c) = 0;
    *(s32 *) (self + 0x50) = 0;
    *(s32 *) (self + 0x54) = 0;
    *(s32 *) (self + 0x58) = 0;
    *(u16 *) (self + 0x76) = 0;
    *(u16 *) (self + 0x74) = *(s32 *) (self + 8);
    if (*(u16 *) (self + 0x74) != 0) {
        u16 *savedLook = (u16 *) (gState + 0x47b4);
        heroId         = savedLook[0x12];
        if (heroId == 0x3a || heroId == 0x3c) {
            *(u16 *) (self + 0x76) = 1;
        }
    }
    *(u16 *) (self + 0x78) = 0;
    *(u16 *) (self + 0x7a) = 20;
    *(u16 *) (self + 0x7c) = 0;
    *(u16 *) (self + 0x7e) = 0;
    *(s32 *) (self + 0x68) = 0;
    *(s32 *) (self + 0x6c) = 0xc800;
    *(s32 *) (self + 0x70) = 0x8000;
    *(s32 *) (self + 0x5c) = 0;
    *(s32 *) (self + 0x60) = 0x9000;
    *(s32 *) (self + 0x64) = 0x1c000;
    *(u8 *) (self + 0x80)  = 0;
    *(u8 *) (self + 0x81)  = 0;
    *(u8 *) (self + 0x82)  = 0;
    *(u8 *) (self + 0x83)  = 0;
    Mem_Set(self + 0x28, 0, 0x18);
    Mem_Set(self + 0x24, 0, 4);
    *(u8 *) (self + 0x40) = 0;
    if ((u16) (*(u16 *) (self + 0x74) + 0xfffb) <= 1) {
        *(u8 *) (self + 0x40) = 0xfe;
    }
    return self;
}
