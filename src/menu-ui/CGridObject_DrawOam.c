/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern s32 gScreen;
extern u8 gOam;
void Oam_WriteEntry(s32 idx, u16 *v);

/* Draws the furniture footprint on the blueprint with 4 hardware sprites, one per corner, at the object position
 * and with its palette. */
s32 CGridObject_DrawOam(CGridObject *self) {
    s32 i      = 0;
    u8 *corner = ((u8 *) self);
    u16 oamAttr[3];

    do {
        u16 a      = *(u16 *) (corner + 0x80);
        s32 posY   = self->drawY;
        s32 screen = gScreen;
        u16 attr1;
        s32 posX;
        u8 *oamState;
        s32 t2;
        u16 attr2;
        u16 tileBase;
        u8 oamIndex;

        oamAttr[0] = (u16) ((a & 0xff00) | ((a + (posY >> 12)) & 0xff));
        attr1      = *(u16 *) (corner + 0x82);
        posX       = self->drawX;
        oamState   = (u8 *) &gOam + screen * 0x132c + 0x1000;
        oamAttr[1] = (u16) ((attr1 & 0xfe00) | ((attr1 + (posX >> 12)) & 0x1ff));
        t2         = self->velocity.y;
        attr2      = *(u16 *) (corner + 0x84);
        tileBase   = self->tileBase;
        oamIndex   = oamState[0x329];
        oamAttr[2] = (u16) (tileBase + (attr2 | ((((u32) (t2 << 16)) >> 28) << 12)));
        Oam_WriteEntry(oamIndex, oamAttr);
        i++;
        corner += 6;
    } while (i < 4);
    return 1;
}
