/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK CActorHero_RefreshLook();

/* Copies a 0x24-byte appearance structure into the player Sim (+0x220) then refreshes model, textures and
 * palettes. */
void CActorHero_ApplyLook(void *self, void *look) {
    s32 i;
    u8 node;
    void *temp_r2;

    i = 0;
    do {
        node    = M2C_FIELD((look + i), u8 *, 0x1C);
        temp_r2 = self + i;
        i += 1;
        M2C_FIELD(temp_r2, u8 *, 0x23C) = node;
    } while (i < 3);
    ((CActorHero *) self)->faceTexture        = (u16) M2C_FIELD(look, u16 *, 0);
    ((CActorHero *) self)->topTexture         = (u16) M2C_FIELD(look, u16 *, 2);
    ((CActorHero *) self)->bottomTexture      = (u16) M2C_FIELD(look, u16 *, 4);
    ((CActorHero *) self)->topColorA          = (u16) M2C_FIELD(look, u16 *, 6);
    ((CActorHero *) self)->bottomColorA       = (u16) M2C_FIELD(look, u16 *, 8);
    ((CActorHero *) self)->bottomColorB       = (u16) M2C_FIELD(look, u16 *, 0xA);
    ((CActorHero *) self)->topColorB          = (u16) M2C_FIELD(look, u16 *, 0xC);
    ((CActorHero *) self)->bottomColorC       = (u16) M2C_FIELD(look, u16 *, 0xE);
    ((CActorHero *) self)->skinTone           = (u16) M2C_FIELD(look, u16 *, 0x12);
    ((CActorHero *) self)->temporaryTan       = (u16) M2C_FIELD(look, u16 *, 0x14);
    ((CActorHero *) self)->hairColor          = (u16) M2C_FIELD(look, u16 *, 0x16);
    ((CActorHero *) self)->hairAccessoryColor = (u16) M2C_FIELD(look, u16 *, 0x10);
    ((CActorHero *) self)->unk_240            = (u8) M2C_FIELD(look, u8 *, 0x20);
    CActorHero_RefreshLook();
}
