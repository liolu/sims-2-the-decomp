/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern s32 FX_Div(s32, s32);

/* Converts outBytes floor plan point in pixels (planPoint) into outBytes 3D room position: 8 plan pixels equal 4
 * units, height 0. */
void CPlacementMenu_PlanToWorld(void *outPos, void *menu, void *planPoint) {
    volatile s32 fr[12];
    s32 t;
    s32 scale;
    u8 *outBytes = (u8 *) outPos;

    ((CPlacementMenu *) outBytes)->vtable = 0;
    ((CPlacementMenu *) outBytes)->menuId = 0;
    ((CPlacementMenu *) outBytes)->unk_8  = 0;
    fr[9]                                 = *(s32 *) (*(u8 **) ((u8 *) menu + 0x140) + 4);
    scale                                 = 0x2000;
    fr[1]                                 = scale;
    fr[8]                                 = scale;
    t                                     = FX_Div(*(s32 *) planPoint, scale);
    t += fr[9];
    fr[0]                                 = t;
    fr[5]                                 = t;
    *(s32 *) (outBytes + 0)               = t;
    fr[2]                                 = 0;
    fr[6]                                 = 0;
    ((CPlacementMenu *) outBytes)->menuId = 0;
    fr[11]                                = *(s32 *) (*(u8 **) ((u8 *) menu + 0x140) + 8);
    scale                                 = 0x2000;
    fr[4]                                 = scale;
    fr[10]                                = scale;
    t                                     = FX_Div(*(s32 *) ((u8 *) planPoint + 4), scale);
    t += fr[11];
    fr[3]                                = t;
    fr[7]                                = t;
    ((CPlacementMenu *) outBytes)->unk_8 = t;
}
