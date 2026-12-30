/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

typedef struct {
    s32 flags;
    s32 pad;
    s32 v;
    s32 pad2[5];
} E;
extern E gFades[];
extern s32 gScreen;
void Fade_QueueBrightness(s32);
s32 GXx_GetMasterBrightness_(s32);
void GXx_SetMasterBrightness_(s32, s32);
void G2x_SetBlendBrightness_(s32, s32, s32);

/* Advances the return from black by a step of 2 (brightness toward 0); returns 0 when finished. */
s32 Fade_StepFromBlack(s32 layer) {
    s32 i, brightness;
    i = gScreen;
    if (gFades[i].flags & 4) {
        brightness = gFades[i].v;
        if (layer == 0x3f) {
            if (i == 0) {
                if (brightness != GXx_GetMasterBrightness_(REG_MASTER_BRIGHT)) {
                    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
                }
            } else {
                if (brightness != GXx_GetMasterBrightness_(REG_MASTER_BRIGHT_SUB)) {
                    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT_SUB, brightness);
                }
            }
        } else if (i == 0) {
            G2x_SetBlendBrightness_(REG_BLDCNT, 1 << layer, brightness);
        } else {
            G2x_SetBlendBrightness_(REG_BLDCNT_SUB, 1 << layer, brightness);
        }
    }
    i = gScreen;
    if (gFades[i].v != 0) {
        gFades[i].v += 2;
        if (gFades[i].v > 0) {
            gFades[i].v = 0;
        }
        Fade_QueueBrightness(gFades[i].v);
        return 1;
    }
    return 0;
}
