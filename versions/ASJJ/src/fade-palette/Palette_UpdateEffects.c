/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 f0, f1, f2, f3, f4, f5, f6, f7;
} E8;
typedef struct {
    E8 e[12];
} G60;
typedef struct {
    u16 f0;
    u8 pad[0x16];
} E18;
typedef struct {
    E18 e[12];
} G120;

extern G60 data_02139310[];
extern u32 gScreen;
extern G120 data_021394d0[];
extern u32 data_021392d0[];
extern void Palette_UpdateFade(E18 *);

/* Each frame, advances the 12 color rotations and 12 palette fades of the current screen. */
void Palette_UpdateEffects(void) {
    u32 j;
    u32 activeFades;
    u32 i;
    E8 *cycle;
    for (i = 0; i < 12; i++) {
        u8 cycleFlags;
        u8 b8;
        cycle      = &data_02139310[gScreen].e[i];
        cycleFlags = cycle->f0;
        if ((cycleFlags & 1) != 0) {
            if (cycle->f2 == 0) {
                if ((cycleFlags & 0x20) != 0) {
                    if (cycle->f4 == cycle->f3) {
                        cycle->f4 = cycle->f5;
                    } else {
                        cycle->f4 = cycle->f4 - 1;
                    }
                } else {
                    if (cycle->f4 == cycle->f5) {
                        cycle->f4 = cycle->f3;
                    } else {
                        cycle->f4 = cycle->f4 + 1;
                    }
                }
                b8 = cycle->f0;
                if ((b8 & 0x10) != 0) {
                    if ((b8 & 0x20) != 0) {
                        if (cycle->f4 == cycle->f3) {
                            cycle->f0 = b8 ^ 0x20;
                        }
                    } else {
                        if (cycle->f4 == cycle->f5) {
                            cycle->f0 = b8 ^ 0x20;
                        }
                    }
                }
                cycle->f0 = cycle->f0 | 2;
                cycle->f2 = cycle->f1;
            } else {
                cycle->f2 = cycle->f2 - 1;
            }
        }
    }
    activeFades = 0;
    j           = 0;
    do {
        if (activeFades > data_021392d0[gScreen]) {
            return;
        }
        if ((data_021394d0[gScreen].e[j].f0 & 1) != 0) {
            Palette_UpdateFade(&data_021394d0[gScreen].e[j]);
            activeFades = (activeFades + 1) & 0xFF;
        }
        j++;
    } while (j < 12);
}
