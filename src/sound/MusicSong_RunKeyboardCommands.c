/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 p2[0x20];
    u8 f22;
    u8 p23;
} C;

typedef struct {
    u8 p0[0x3c];
    C ch[0x40];
} G;

typedef struct {
    u8 p0[3];
    u8 f3[3];
    s8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
} P;

extern G *gMusicModule;
void Music_TriggerChannel(u8, s32);

/* Runs the keyboard commands of commands until code 10: 1 note (13 = release), 2 octave up, 3 octave down, 9
 * toggles the three-note hold mode. */
void MusicSong_RunKeyboardCommands(u8 *commands, P *keyboard) {
    s32 i;
    C *channel;
    u32 channelIndex;

    while (*commands != 10) {
        switch (*commands) {
            case 1:
                if (commands[1] == 13) {
                    keyboard->f3[keyboard->f8] = 13;
                    if (keyboard->f9 == 0) {
                        channelIndex = keyboard->f8 + 0x20;
                        channel      = &gMusicModule->ch[channelIndex];
                        channel->f0  = 0x7f;
                        channel->f1  = 0;
                        channel->f22 = 1;
                        Music_TriggerChannel(channelIndex, 0);
                    }
                } else {
                    if (keyboard->f9 != 0) {
                        keyboard->f8++;
                        if (keyboard->f8 >= 3) {
                            keyboard->f8 = 0;
                        }
                    }
                    keyboard->f3[keyboard->f8] = commands[1];
                    channelIndex               = keyboard->f8 + 0x20;
                    {
                        u8 n         = commands[1] + 0x3c + keyboard->f6 * 12;
                        u8 v         = keyboard->f7;
                        channel      = &gMusicModule->ch[channelIndex];
                        channel->f0  = n;
                        channel->f1  = v;
                        channel->f22 = 1;
                        if (v != 0) {
                            channel->f22 |= 2;
                        }
                    }
                    Music_TriggerChannel(channelIndex, 0);
                }
                break;
            case 2:
                if (keyboard->f6 == 0) {
                    keyboard->f6 = 1;
                } else {
                    keyboard->f6 = 0;
                }
                break;
            case 3:
                if (keyboard->f6 == 0) {
                    keyboard->f6 = -1;
                } else {
                    keyboard->f6 = 0;
                }
                break;
            case 9:
                keyboard->f9 ^= 1;
                if (keyboard->f9 == 0) {
                    for (i = 0; i < 3; i++) {
                        if (keyboard->f3[i] == 13) {
                            channelIndex = i + 0x20;
                            channel      = &gMusicModule->ch[channelIndex];
                            channel->f0  = 0x7f;
                            channel->f1  = 0;
                            channel->f22 = 1;
                            Music_TriggerChannel(channelIndex, 0);
                        }
                    }
                }
                break;
        }
        commands += 2;
    }
}
