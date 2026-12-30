/* compiler: 1.2/sp2p3 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
extern u8 data_0213d04c;
extern u8 data_0213d050;
extern s32 gScreen;

/* Identical copy of CActorSprite_ReleasePalette, called during the sprite update. */
void CActorSprite_ReleasePaletteOnUpdate(u8 *self) {
    u32 flags;
    u32 q;
    s32 b;
    s32 i;
    u8 *t;
    q = *(u32 *) (self + 4) & 0x8000000;
    if (q == 0) {
        return;
    }
    if (q == 0) {
        return;
    }
    *(u32 *) (self + 4) &= ~0x8000000;
    b = gScreen * 0xc4;
    i = ((u32) (*(u32 *) (self + 0x14) << 16) >> 28) * 0xc;
    t = &data_0213d050 + b;
    if (((volatile u8 *) i)[(s32) t] == 0) {
        return;
    }
    *(u8 *) (t + i) = *(u8 *) (t + i) - 1;
    if (*(u8 *) (t + i) != 0) {
        return;
    }
    if (!(*(u8 *) (i + (&data_0213d050 + 1 + b)) & 2)) {
        *(u16 *) (i + (&data_0213d04c + b)) = 0xff;
    }
}
