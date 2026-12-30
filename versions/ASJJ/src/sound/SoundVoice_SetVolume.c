/* compiler: 1.2/sp2p3 */
#include "m2c.h"
void SoundVoice_UpdateVolumePan(u32 h);
typedef struct {
    s32 p;
    u8 pad4[2];
    s8 vol;
    u8 pad7;
    u16 id;
    u8 padA;
    u8 b0 : 1;
    u8 state : 6;
    u8 b7 : 1;
    u8 rest[0x38];
} Ent;
extern Ent gSoundVoiceSlots[];
static inline s32 valid(u32 h) {
    Ent *e;
    if (h != 0xFFFFFFFF) {
        e = &gSoundVoiceSlots[h & 0xFF];
        if ((h & 0xFF) < 0x10 && e->p != 0 && e->id == (h >> 8) && e->state <= 1) {
            return 1;
        }
    }
    return 0;
}

/* Writes the volume of valid effect handle, clamped to 0..0x40, then recomputes its actual volume. */
void SoundVoice_SetVolume(u32 handle, s32 arg1) {
    if (arg1 > 0x40) {
        arg1 = 0x40;
    }
    if (arg1 < 0) {
        arg1 = 0;
    }
    if (!valid(handle)) {
        return;
    }
    gSoundVoiceSlots[handle & 0xFF].vol = arg1;
    SoundVoice_UpdateVolumePan(handle);
}
