/* compiler: 1.2/sp2p3 */
#include "nds_regs.h"
typedef int s32;
typedef struct {
    s32 a[8];
} E;
extern E gFades[];
extern E data_0213d928[];
extern s32 gScreen;
s32 GXx_GetMasterBrightness_(s32);
void GXx_SetMasterBrightness_(s32, s32);
void G2x_SetBlendBrightness_(s32, s32, s32);
void Fade_QueueBrightness(s32);

/* Advances the fade to black by a step of 2 (brightness down to -16); returns 0 when finished. */
s32 Fade_StepToBlack(s32 layer) {
    s32 brightness;
    if (gFades[gScreen].a[0] & 4) {
        brightness = data_0213d928[gScreen].a[0];
        if (layer == 0x3F) {
            if (gScreen == 0) {
                if (brightness != GXx_GetMasterBrightness_(REG_MASTER_BRIGHT)) {
                    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
                }
            } else if (brightness != GXx_GetMasterBrightness_(REG_MASTER_BRIGHT_SUB)) {
                GXx_SetMasterBrightness_(REG_MASTER_BRIGHT_SUB, brightness);
            }
        } else if (gScreen == 0) {
            G2x_SetBlendBrightness_(REG_BLDCNT, 1 << layer, brightness);
        } else {
            G2x_SetBlendBrightness_(REG_BLDCNT_SUB, 1 << layer, brightness);
        }
    }
    if (data_0213d928[gScreen].a[0] > -0x10) {
        data_0213d928[gScreen].a[0] = data_0213d928[gScreen].a[0] - 2;
        if (data_0213d928[gScreen].a[0] < -0x10) {
            data_0213d928[gScreen].a[0] = -0x10;
        }
        Fade_QueueBrightness(data_0213d928[gScreen].a[0]);
        return 1;
    }
    return 0;
}
