/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern s32 BinkWait(u8 *a);
extern void BinkDoFrame(u8 *a);
extern s32 BinkShouldSkip(u8 *a);
extern void BinkNextFrame(u8 *a);
extern void Video_CenterRects(u8 *a);
extern void BinkCopyToBuffer(u8 *a, u8 *b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void Mem_DmaCopy(s32 a, u8 *b, u8 *c, s32 d, s32 e);

/* Decodes and shows the next frame of video player; arg1 = 1 forces it, returns 1 at the end. */
u8 Video_Update(VideoPlayer *player, s32 arg1) {
    u8 *alphaPlane;
    s32 i;
    s32 frameIndex;
    u8 *frameBuffers;
    u8 *bink;
    s32 dstX;
    s32 dstY;
    s32 copyFlags;

    if (BinkWait(player->bink) == 0 || arg1 == 1) {
        BinkDoFrame(player->bink);
        if (player->centerVideo != 0) {
            Video_CenterRects(((u8 *) player));
        }
        if (BinkShouldSkip(player->bink) == 0 || player->allowSkip == 0) {
            dstX      = player->unk_34 >> 12;
            dstY      = player->unk_38 >> 12;
            copyFlags = player->binkFlags | 0x80009;
            BinkCopyToBuffer(player->bink, (u8 *) player->frameBuffer, 0x200, 0xc0, dstX, dstY, copyFlags);
            if (player->hasAlpha != 0) {
                frameBuffers = *(u8 **) (player->bink + 0xb8);
                frameIndex   = *(s32 *) (frameBuffers + 0x14);
                alphaPlane   = *(u8 **) (frameBuffers + frameIndex * 0x30 + 0x40);
                i            = 0;
                do {
                    if (alphaPlane[i] != 0) {
                        ((u16 *) (u8 *) player->frameBuffer)[i] |= 0x8000;
                    }
                    i++;
                } while (i < 0xc000);
            } else if (player->directToVram == 0) {
                i = 0;
                do {
                    ((u16 *) (u8 *) player->frameBuffer)[i] |= 0x8000;
                    i++;
                } while (i < 0xc000);
            }
            if (player->directToVram == 1) {
                *(volatile s32 *) 0x4000000 = *(volatile s32 *) 0x4000000 ^ 0x40000;
                player->frameBuffer ^= 0x20000;
            } else {
                Mem_DmaCopy(3, (u8 *) player->frameBuffer, (u8 *) player->screenBuffer, 0x18000, 0x10);
            }
        }
        bink = player->bink;
        if (*(s32 *) (bink + 0xc) == *(s32 *) (bink + 0x8)) {
            *(s32 *) (bink + 0xc) = 0;
            player->finished      = 1;
        }
        BinkNextFrame(player->bink);
    }
    return player->finished;
}
