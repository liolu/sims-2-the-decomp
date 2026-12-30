/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 op;
    u8 arg;
} Cmd;

typedef struct {
    s32 a, b, c;
} S12;

typedef struct {
    u16 cnt;
    u8 b2;
    u8 b3[2];
    u8 b5;
    s8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
    u8 bc;
    u8 bd;
} Snd;

typedef struct {
    u8 p0[0x14];
    u8 *p14;
    u8 p18[0x23];
    u8 b3b;
} G;

extern G *gMusicModule;

void MusicSong_ApplyTrackMask(Snd *);
void MusicPattern_ReadCell(u8 **, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
void Music_SetSlotTempo(s32, u32);
void SoundFilter_MakeNone(S12 *);
void Sound_SetOutputFilter(S12);
void SoundFilter_MakeParams(S12 *, s32, s32, s32, s32);

/* Runs the mixer commands: 0 track mute, 4 instrument, 5 variation, 6 tempo (steps of 5, from 50 to 200), 7 and 8
 * output filter, 10 end. isPlaying is non-zero while the music is playing. */
void MusicSong_RunMixerCommands(Cmd *cmds, Snd *song, u8 **patternTable, s32 isPlaying) {
    S12 r2;
    S12 r;
    u8 *cursor;
    u8 a, b, c, d, e, f;
    Cmd *cmd;
    Cmd *variationScan;
    Cmd *variationCmd;
    Cmd *instrumentScan;
    Cmd *instrumentCmd;
    Cmd *cutoffCmd;
    Cmd *resonanceCmd;
    s32 startRow;
    s32 filterType;
    s32 frequency;

    for (cmd = cmds; cmd->op != 10; cmd++) {
        if (cmd->op == 0) {
            song->b2 ^= 1 << cmd->arg;
        }
    }
    MusicSong_ApplyTrackMask(song);

    variationCmd = 0;
    for (variationScan = cmds; variationScan->op != 10; variationScan++) {
        if (variationScan->op == 5) {
            variationCmd = variationScan;
        }
    }
    if (variationCmd != 0) {
        song->bd = variationCmd->arg;
        if (isPlaying != 0) {
            cursor    = patternTable[song->bd * 2 + 1] + 1;
            startRow  = song->cnt & 0xf;
            song->cnt = 0x10;
            if (startRow != 0) {
                while (song->cnt > startRow) {
                    if (song->cnt != 0x10) {
                        MusicPattern_ReadCell(&cursor, &a, &b, &c, &d, &e, &f);
                    }
                    while (*cursor != 0) {
                        MusicPattern_ReadCell(&cursor, &a, &b, &c, &d, &e, &f);
                    }
                    cursor++;
                    song->cnt--;
                }
                MusicPattern_ReadCell(&cursor, &a, &b, &c, &d, &e, &f);
                gMusicModule->p14 = cursor;
            } else {
                gMusicModule->p14 = cursor;
            }
        }
    }

    instrumentCmd = 0;
    for (instrumentScan = cmds; instrumentScan->op != 10; instrumentScan++) {
        if (instrumentScan->op == 4) {
            instrumentCmd = instrumentScan;
        }
    }
    if (instrumentCmd != 0) {
        song->b7 = instrumentCmd->arg == 3 ? 5 : instrumentCmd->arg + 1;
    }

    for (cmd = cmds; cmd->op != 10; cmd++) {
        if (cmd->op == 6) {
            if (cmd->arg == 0) {
                if (song->bc < 200) {
                    song->bc += 5;
                }
            } else {
                if (song->bc > 50) {
                    song->bc -= 5;
                }
            }
            Music_SetSlotTempo(gMusicModule->b3b, song->bc);
        }
    }
    MusicSong_ApplyTrackMask(song);

    cutoffCmd    = 0;
    resonanceCmd = 0;
    for (cmd = cmds; cmd->op != 10; cmd++) {
        if (cmd->op == 7) {
            cutoffCmd = cmd;
        } else if (cmd->op == 8) {
            resonanceCmd = cmd;
        }
    }
    if (cutoffCmd == 0 && resonanceCmd == 0) {
        return;
    }
    if (cutoffCmd != 0) {
        song->ba = cutoffCmd->arg;
    }
    if (resonanceCmd != 0) {
        song->bb = resonanceCmd->arg;
    }
    if (song->ba < 13) {
        frequency  = song->ba * song->ba * 0x2c + 0x200;
        filterType = 3;
    } else if (song->ba > 13) {
        frequency  = (song->ba - 12) * 100;
        filterType = 4;
    } else {
        SoundFilter_MakeNone(&r2);
        Sound_SetOutputFilter(r2);
        return;
    }
    SoundFilter_MakeParams(&r, filterType, 0x8000, frequency, song->bb + 1);
    Sound_SetOutputFilter(r);
}
