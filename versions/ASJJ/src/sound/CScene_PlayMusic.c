/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gState[];

s32 Time_GetDayPeriod(u8 *a);
s32 Room_GetMusic(u32 a, s32 b);
void Music_Play(void);
void MusicSong_Play(s32 a, s32 b);
void Music_StopAll(void);

/* Restarts the room music: player's choice at State+0x44A4 + room (0x2A = automatic by time of day, 0x2B and above
 * = created song). */
void CScene_PlayMusic(CScene *self) {
    u8 *state;
    u32 flags;
    u32 musicId;
    s32 dayPeriod;

    state   = *(u8 **) gState;
    flags   = *(u32 *) state;
    musicId = state[(u32) self->roomId + 0x4000 + 0x4a4];
    if (flags & 0x20) {
        musicId = 0x16;
    } else if (musicId == 0x2A) {
        dayPeriod = Time_GetDayPeriod(state + 0x47f8);
        musicId   = Room_GetMusic((u32) self->roomId, dayPeriod);
    }
    if (musicId < 0x2A) {
        Music_Play();
        return;
    }
    if (musicId > 0x2A) {
        MusicSong_Play(musicId - 0x2B, 0);
        return;
    }
    Music_StopAll();
}
