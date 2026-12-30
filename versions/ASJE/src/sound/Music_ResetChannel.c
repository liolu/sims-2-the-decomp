/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"
void Mem_Set(void *, s32, u32);
typedef struct E {
    u8 pad[8];
    u8 x8;
    u8 pad9[0x21 - 9];
    u8 a : 2;
    u8 b : 2;
    u8 c : 2;
    u8 d : 2;
    u8 pad22[2];
} E;
typedef struct G {
    u8 pad[0x3c];
    E arr[1];
} G;
extern G *gMusicModule;

/* Clears channel idx of the current music module (0x24 bytes, from +0x3C) and detaches it from any voice (0xFF);
 * no effect if idx = 0xFF. */
void Music_ResetChannel(u32 idx) {
    E *channel;
    if (idx == 0xff) {
        return;
    }
    channel = &gMusicModule->arr[idx];
    Mem_Set(channel, 0, sizeof(E));
    channel->x8 = 0xff;
    channel->a  = 0;
    channel->b  = 0;
    channel->c  = 0;
}
