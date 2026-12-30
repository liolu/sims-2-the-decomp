/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Text_SetFont(s32, s32, s32);
void Text_SetNumberParam(u32, s32);
s32 Text_DrawLine(s32, s32, s32, void *, s32);
void *Text_GetString(s32);
void Music_PlayRingtone(s32);
void MusicSong_PlayRingtone(u8);
extern u8 *gState;

/* Page 4: ringtone choice, kept at State+0x31C5: 0 to 3 = music 0x19 to 0x1C, 4 to 6 = tunes composed by the
 * player (State+0x46DC, 0x40 bytes each). */
void CCellphoneMenu_UpdateRingtones(u8 *self, s32 *textY) {
    s32 sp4;
    u8 row;
    u8 *songData;

    if (*(u8 *) (self + 0x861) != 0) {
        row = (u8) * (s8 *) (self + 0x8A);
        if ((s32) row < (s32) * (s8 *) (self + 0x8A) + 4) {
            sp4 = 5;
        loop_3:
            if (*(s8 *) (self + 0x8A) < 8) {
                if (row == *(s8 *) (self + 0x89)) {
                    Text_SetFont(6, 0, -1);
                } else {
                    Text_SetFont(sp4, 0, -1);
                }
                if ((u32) row < 4U) {
                    Text_SetNumberParam((u32) row, 0);
                    *textY =
                        Text_DrawLine(*textY, 0x80, ((row - *(s8 *) (self + 0x8A)) * 0x14) + 0x2E, Text_GetString(0x817), 1);
                } else if ((u32) row < 7U) {
                    songData = gState + ((row - 4) << 6) + 0x46DC;
                    if (songData[0xF] != 0) {
                        *textY = Text_DrawLine(*textY, 0x80, ((row - *(s8 *) (self + 0x8A)) * 0x14) + 0x2E, songData, 1);
                    } else {
                        *textY = Text_DrawLine(*textY, 0x80, ((row - *(s8 *) (self + 0x8A)) * 0x14) + 0x2E,
                                               Text_GetString(0x818), 1);
                    }
                } else {
                    *textY =
                        Text_DrawLine(*textY, 0x80, ((row - *(s8 *) (self + 0x8A)) * 0x14) + 0x2E, Text_GetString(0x816), 1);
                }
                row += 1;
                if ((s32) row < (s32) * (s8 *) (self + 0x8A) + 4) {
                    goto loop_3;
                }
            }
        }
        if (*(s8 *) (self + 0x89) == 0) {
            *(u8 *) (self + 0x27) = 1;
            *(u8 *) (self + 0x26) = 0;
        } else if (*(s8 *) (self + 0x89) < 7) {
            *(u8 *) (self + 0x27) = 1;
            *(u8 *) (self + 0x26) = 1;
        } else {
            *(u8 *) (self + 0x27) = 0;
            *(u8 *) (self + 0x26) = 1;
        }
    }
    if (*(u8 *) (self + 0x8E) != 0) {
        *(s8 *) (self + 0x89) += 1;
        if (*(s8 *) (self + 0x89) >= 8) {
            *(s8 *) (self + 0x89) = 7;
        }
        if (*(s8 *) (self + 0x89) > *(s8 *) (self + 0x8A) + 3) {
            *(s8 *) (self + 0x8A) += 1;
        }
        return;
    }
    if (*(u8 *) (self + 0x8F) != 0) {
        *(s8 *) (self + 0x89) -= 1;
        if (*(s8 *) (self + 0x89) >= 8 || *(s8 *) (self + 0x89) < 0) {
            *(s8 *) (self + 0x89) = 0;
        }
        if (*(s8 *) (self + 0x89) < *(s8 *) (self + 0x8A)) {
            *(s8 *) (self + 0x8A) -= 1;
        }
        return;
    }
    if (*(u8 *) (self + 0x90) == 0) {
        return;
    }
    if (*(s8 *) (self + 0x89) < 4) {
        Music_PlayRingtone(*(s8 *) (self + 0x89) + 0x19);
        *(s8 *) (gState + 0x3000 + 0x1C5) = *(s8 *) (self + 0x89);
        return;
    }
    if (*(s8 *) (self + 0x89) < 7) {
        if (*(u8 *) (gState + ((((u8) (*(s8 *) (self + 0x89) - 4)) << 6)) + 0x4000 + 0x6EB) == 0) {
            return;
        }
        MusicSong_PlayRingtone((u8) (*(s8 *) (self + 0x89) - 4));
        *(s8 *) (gState + 0x3000 + 0x1C5) = *(s8 *) (self + 0x89);
        return;
    }
    *(u8 *) (self + 0x88) = 0;
}
