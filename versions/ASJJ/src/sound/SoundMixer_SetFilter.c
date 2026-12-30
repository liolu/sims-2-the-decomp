/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Cfg {
    u8 type;
    s32 a;
    s32 b;
} Cfg;

typedef struct Cam {
    s32 x;
    s32 y;
    s32 z;
    u8 pad[0x20];
    u8 active;
    u8 pad2[3];
} Cam;

typedef struct G {
    s32 x0;
    s32 x4;
    u8 pad[0x590 - 8];
    Cfg cfg;
    u8 buf[0x20];
    Cam cam[2];
} G;

extern G gSoundMixer;
extern u8 data_021366ac[];
extern u8 data_02142904[];
extern u8 data_021428f8[];
u8 *Mem_Copy(u8 *, u8 *, u32);
void SoundFilter_ComputeCoefs(u8 *);

/* Installs a filter on the left and right buffers of the software mixer: types 0 and 1 are presets, 2 to 6 are
 * computed, 7 is none. */
void SoundMixer_SetFilter(Cfg params) {
    gSoundMixer.cfg.type      = params.type;
    gSoundMixer.cfg.a         = params.a;
    gSoundMixer.cfg.b         = params.b;
    gSoundMixer.cam[0].active = 1;
    gSoundMixer.cam[0].x      = gSoundMixer.x0;
    gSoundMixer.cam[0].y      = gSoundMixer.x4;
    gSoundMixer.cam[0].z      = 0x800;
    gSoundMixer.cam[1].active = 1;
    gSoundMixer.cam[1].x      = gSoundMixer.x0 + 0x1000;
    gSoundMixer.cam[1].y      = gSoundMixer.x4;
    gSoundMixer.cam[1].z      = 0x800;
    if (gSoundMixer.cfg.type < 2) {
        Mem_Copy(data_02142904, data_021366ac + gSoundMixer.cfg.type * 0x20, 0x20);
    } else if (gSoundMixer.cfg.type < 7) {
        SoundFilter_ComputeCoefs(data_021428f8);
    }
}
