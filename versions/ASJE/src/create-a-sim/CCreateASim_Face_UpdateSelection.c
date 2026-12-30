/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct B18 {
    u8 b[18];
} B18;
extern B18 data_ov003_02150938;
extern u8 gFaceTextures[];

s32 CActorHero_GetFaceTexture(void *);
s32 CCreateASim_HitTest(u8 *, s32, u8 *, s32, s32, s32);
void CCreateASim_SetFaceTexture(u8 *, s32);

/* Picks the touched face among nine, or finds the current one if syncOnly is non-zero; moves the frame and applies
 * the texture. Returns 1 if changed. */
s32 CCreateASim_Face_UpdateSelection(CCreateASim_Face *self, s32 syncOnly) {
    s32 i;
    s32 v;
    u8 *menu;
    u8 *textureRow;
    s32 changed;
    s32 tmp;
    s32 posX;
    s32 face;
    volatile s32 fr[4];
    B18 zones;

    changed = 0;
    zones   = data_ov003_02150938;
    face    = -1;
    if (syncOnly != 0) {
        v = CActorHero_GetFaceTexture(*(void **) (self->menu + *(u16 *) (self->menu + 0x76) * 4 + 0x48));
        if (v != 0xffff) {
            textureRow = (u8 *) (tmp = *(u16 *) (self->menu + 0x76) * 18) + (s32) gFaceTextures;
            for (i = 0; i < 9; i++) {
                if (v == ((u16 *) textureRow)[i]) {
                    face = i;
                }
            }
        } else {
            face = 0;
        }
    } else {
        face = CCreateASim_HitTest(self->menu, 9, zones.b, 0x30, 0x28, 1);
    }

    if (face != -1) {
        menu = self->menu;
        i    = *(u16 *) (menu + 0x76);
        v    = CActorHero_GetFaceTexture(*(void **) (menu + i * 4 + 0x48));
        if (v != *(u16 *) (gFaceTextures + i * 18 + face * 2)) {
            goto action;
        }
    }
    if (syncOnly != 0) {
    action:
        self->selectedFace                       = face;
        posX                                     = zones.b[face * 2] << 12;
        fr[0]                                    = posX;
        fr[2]                                    = posX;
        *(s32 *) (*(u8 **) self->sprites + 0x50) = posX;
        tmp                                      = zones.b[1 + face * 2] << 12;
        fr[1]                                    = tmp;
        fr[3]                                    = tmp;
        *(s32 *) (*(u8 **) self->sprites + 0x54) = tmp;
        menu                                     = self->menu;
        CCreateASim_SetFaceTexture(menu, *(u16 *) (gFaceTextures + *(u16 *) (menu + 0x76) * 18 + face * 2));
        changed = 1;
    }
    return changed;
}
