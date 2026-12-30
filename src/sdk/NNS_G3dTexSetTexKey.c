#include "m2c.h"

typedef struct Func020EE510Obj {
    u8 unk_00[0x8];
    s32 unk_08;
    u8 unk_0C[0xC];
    s32 unk_18;
} Func020EE510Obj;

/* Stores in the texture resource the non-null VRAM keys: texKey for the normal textures (+0x08), tex4x4Key for the
 * 4x4 textures (+0x18). */
void NNS_G3dTexSetTexKey(Func020EE510Obj *resTex, s32 texKey, s32 tex4x4Key) {
    if (texKey != 0) {
        resTex->unk_08 = texKey;
    }
    if (tex4x4Key != 0) {
        resTex->unk_18 = tex4x4Key;
    }
}
