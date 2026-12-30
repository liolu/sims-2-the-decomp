/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator<<(s32 n) const {
        return Fx32(v << n);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Ent {
    s32 p;
    u8 vol;
    u8 unk_05;
    u8 vol2;
    u8 pan;
    u16 id;
    u8 ch;
    u8 b0 : 1;
    u8 state : 6;
    u8 is3d : 1;
    u8 unk_0C[0x38 - 0xc];
    Vec3 pos;
};

struct G {
    u8 unk_00[0x61c];
    Vec3 listener;
    u8 unk_628[0x665 - 0x628];
    u8 vol;
};

struct Hw {
    u8 unk_00[0xc];
    s16 l;
    s16 r;
    u8 unk_10[8];
};

static inline s64 Sq(s32 a) {
    return (s64) a * a;
}

extern "C" {
extern Ent gSoundVoiceSlots[];
extern G gSoundMixer;
extern Vec3 data_02142990;
extern Hw gSoftwareVoices[];
Fx32 Vec3_Dot(const Vec3 *a, const Vec3 *b);
void SND_WaitForFreeCommand(s32);
void SND_SetChannelVolume(s32, s32, s32);
void SND_SetChannelPan(s32, s32);

/* Recomputes volume and panning of effect handle; in 3D, full volume up to 25 units from the player, then fading,
 * silent from 85 units. */
void SoundVoice_UpdateVolumePan(s32 handle) {
    Ent *voice = &gSoundVoiceSlots[handle & 0xff];
    s32 vol;
    s32 pan;
    if (handle == -1) {
        return;
    }
    if (voice->p == 0) {
        return;
    }
    if (voice->state != 0) {
        return;
    }
    if (voice->is3d) {
        Vec3 d                           = voice->pos - gSoundMixer.listener;
        s64 sq                           = Sq(d.x.v) + Sq(d.y.v) + Sq(d.z.v);
        *(volatile u16 *) REG_SQRTCNT    = 1;
        *(volatile s64 *) REG_SQRT_PARAM = sq;
        vol                              = gSoundMixer.vol * (voice->vol * voice->vol2);
        s32 n                            = (Vec3_Dot(&d, &data_02142990) << 7).v;
        while (*(volatile u16 *) REG_SQRTCNT & 0x8000) {
        }
        s32 dist = *(volatile s32 *) REG_SQRT_RESULT;
        if (dist >= 0x64000) {
            pan = 0;
        } else if (dist == 0) {
            *(volatile u16 *) REG_DIVCNT    = 0;
            *(volatile s32 *) REG_DIV_NUMER = n;
            *(volatile u64 *) REG_DIV_DENOM = 1;
        } else {
            *(volatile u16 *) REG_DIVCNT    = 0;
            *(volatile s32 *) REG_DIV_NUMER = n;
            *(volatile u64 *) REG_DIV_DENOM = (u32) dist;
        }
        if (dist >= 0x55000) {
            vol = 0;
        } else if (dist > 0x19000) {
            s32 fade = dist - 0x19000;
            fade     = fade * 128 / 60;
            vol -= fade;
            if (vol < 0) {
                vol = 0;
            }
        }
        if (dist < 0x64000) {
            s32 ratio;
            while (*(volatile u16 *) REG_DIVCNT & 0x8000) {
            }
            ratio = *(volatile s32 *) REG_DIV_RESULT;
            if (dist < 0xa000) {
                pan = dist * ratio / 0xa000;
            } else {
                pan = (0x64000 - dist) * ratio / 0x5a000;
            }
            pan = pan * 200 >> 8;
            if (pan < -128) {
                pan = -128;
            } else if (pan > 128) {
                pan = 128;
            }
        }
        pan += 128;
    } else {
        vol = gSoundMixer.vol * (voice->vol * voice->vol2);
        pan = voice->pan << 2;
    }
    if (voice->b0 == 1) {
        pan = pan * 127 >> 8;
        SND_WaitForFreeCommand(2);
        SND_SetChannelVolume(1 << voice->ch, vol >> 12, 0);
        SND_SetChannelPan(1 << voice->ch, pan);
    } else {
        Hw *swVoice = &gSoftwareVoices[voice->ch];
        swVoice->l  = vol * (256 - pan) >> 12;
        swVoice->r  = vol * pan >> 12;
    }
}
}
