/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 a, b, c, d;
} S16;
typedef struct {
    u8 a, b, c, d;
} B4;

extern s32 gState;

void Music_PlayRingtone(s32 a);
void MusicSong_PlayRingtone(s32 a);
void Sound_Play(s32 a);

/* Rings the phone every 100 frames (200 for a composed tune); after 5 rings, the missed call goes to the messages,
 * signalled by 5 beeps (sound 0xC7). */
void Phone_Update(u8 *phone) {
    s32 i;
    s32 offset;
    u8 *slot;
    u8 *entry;
    u8 *state;
    s32 songIndex;

    if (phone[0x18e] != 0) {
        *(s16 *) (phone + 2) = *(s16 *) (phone + 2) - 1;
        if (*(s16 *) (phone + 2) > 0) {
            return;
        }
        *(s16 *) (phone + 2) = 100;
        state                = (u8 *) gState;
        if ((*(s32 *) state & 0x20) == 0) {
            if (phone[0x195] < 4) {
                Music_PlayRingtone(phone[0x195] + 0x19);
            } else {
                songIndex = phone[0x195] - 4;
                state     = state + (songIndex << 6);
                state     = state + 0x4000;
                if (state[0x6eb] != 0) {
                    MusicSong_PlayRingtone(songIndex);
                    *(s16 *) (phone + 2) = 200;
                } else {
                    phone[0x195] = 0;
                    Music_PlayRingtone(phone[0x195] + 0x19);
                }
            }
        }
        phone[0x194] = phone[0x194] + 1;
        if (phone[0x194] < 5) {
            return;
        }
        if (phone[0x18e] != 0) {
            i = 0;
            while ((u32) i < 0xa) {
                offset = i * 0x24;
                slot   = phone + offset;
                if (slot[0x26] == 0) {
                    entry                         = phone + 8 + offset;
                    *(s32 *) (phone + 8 + offset) = *(s32 *) (phone + 0x170);
                    *(S16 *) (entry + 4)          = *(S16 *) (phone + 0x174);
                    *(B4 *) (entry + 0x14)        = *(B4 *) (phone + 0x184);
                    *(s32 *) (entry + 0x18)       = *(s32 *) (phone + 0x188);
                    *(u16 *) (entry + 0x1c)       = *(u16 *) ((phone + 0x100) + 0x8c);
                    entry[0x1e]                   = phone[0x18e];
                    entry[0x1f]                   = phone[0x18f];
                    *(s32 *) (entry + 0x20)       = *(s32 *) (phone + 0x190);
                    slot[0x27]                    = 0;
                    phone[0]                      = 1;
                    phone[0x194]                  = 0;
                    break;
                }
                i = (u8) (i + 1);
            }
        }
        phone[0x18e] = 0;
        return;
    }
    if (phone[0] == 0) {
        return;
    }
    *(s16 *) (phone + 2) = *(s16 *) (phone + 2) - 1;
    if (*(s16 *) (phone + 2) > 0) {
        return;
    }
    *(s16 *) (phone + 2) = 0x19;
    phone[0x194]         = phone[0x194] + 1;
    state                = (u8 *) gState;
    if ((*(s32 *) state & 0x20) == 0) {
        Sound_Play(0xc7);
    }
    if (phone[0x194] >= 5) {
        phone[0] = 0;
    }
}
