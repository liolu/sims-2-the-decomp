/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};
typedef struct {
    s32 v;
} W;

extern "C" void *Mem_New(s32, s32, s32);
extern "C" void IActorStylus_Ctor(void *, u16);
extern "C" void IActorStylus_SetRegionBox(void *, W, W, W, s32);
extern "C" void CActorSprite_SetResource(void *, void *);
extern "C" u8 data_ov014_0214ae70[];
extern "C" u8 CNavButton_vtable[];

/* Opens a page of the statistics panel: creates the back button to page +4 (5 = quit) at the top right, then calls
 * Open. */
extern "C" void IStatScreen_OpenWithBackButton(void *self) {
    s32 fr[7];
    void *button;
    void *widget;
    s32 panelMenu;
    s32 *q;

    button = Mem_New(0x94, 0, 4);
    if (button != NULL) {
        panelMenu = ((IStatScreen *) self)->menu;
        IActorStylus_Ctor(button, (u16) * (s32 *) ((u8 *) self + 4));
        *(void **) button               = (void *) CNavButton_vtable;
        *(s32 *) ((u8 *) button + 0x90) = panelMenu;
        *(s32 *) ((u8 *) button + 0x10) = (*(s32 *) ((u8 *) button + 0x10) & ~0xC00) | 0x400;
    }
    ((IStatScreen *) self)->backButton = button;
    widget                             = ((IStatScreen *) self)->backButton;
    *(s32 *) ((u8 *) widget + 0x14)    = *(s32 *) ((u8 *) widget + 0x14) & ~0xF000;
    fr[3]                              = 0x20000;
    fr[2]                              = 0x20000;
    fr[1]                              = 0;
    fr[0]                              = 0;
    IActorStylus_SetRegionBox(((IStatScreen *) self)->backButton, *(W *) (fr + 0), *(W *) (fr + 1), *(W *) (fr + 2), 0x20000);
    CActorSprite_SetResource(((IStatScreen *) self)->backButton, (void *) data_ov014_0214ae70);
    fr[4]  = 0xD4000;
    fr[5]  = 0x9000;
    widget = ((IStatScreen *) self)->backButton;
    q      = (s32 *) ((u8 *) widget + 0x50);
    q[0]   = fr[4];
    fr[6]  = fr[5];
    q[1]   = fr[5];
    ((VA *) self)->f1();
}
