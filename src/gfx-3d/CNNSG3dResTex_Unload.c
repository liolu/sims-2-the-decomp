/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK NNS_G3dPlttReleasePlttKey(s32);
M2C_UNK NNS_G3dTexReleaseTexKey(s32, void *, void *);
extern M2C_UNK (*data_02138a6c)(s32);
extern M2C_UNK (*gFreePlttVramFunc)(s32);

/* Detaches the textures and palettes of the NitroSystem resource, frees their VRAM and marks the object as not
 * loaded. */
s32 CNNSG3dResTex_Unload(CNNSG3dResTex *self) {
    s32 resource;

    resource = (s32) self->resTex;
    if (resource != 0) {
        NNS_G3dTexReleaseTexKey(resource, (u8 *) &self->texKey, (u8 *) &self->tex4x4Key);
        NNS_G3dPlttReleasePlttKey((s32) self->resTex);
        if ((s32) self->texKey != 0) {
            data_02138a6c((s32) self->texKey);
        }
        if ((s32) self->tex4x4Key != 0) {
            data_02138a6c((s32) self->tex4x4Key);
        }
        if ((s32) self->plttKey != 0) {
            gFreePlttVramFunc((s32) self->plttKey);
        }
        self->resTex    = 0;
        self->texKey    = 0;
        self->tex4x4Key = 0;
        self->plttKey   = 0;
    }
    self->loaded = 0;
    return 1;
}
