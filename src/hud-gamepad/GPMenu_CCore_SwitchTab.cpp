/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
};
extern "C" M2C_UNK CActorSprite_SetFrame(void *, u8);
extern "C" M2C_UNK CActorSprite_SetResource(void *, M2C_UNK *);
extern "C" M2C_UNK Bg_SetScroll(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK Bg_ClearLayerWithTile(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK Screen_ClearDisplayBits(M2C_UNK);
extern "C" M2C_UNK Bg_HideLayer(M2C_UNK);
extern "C" M2C_UNK data_0211f844;
extern "C" M2C_UNK data_0211f858;
extern "C" M2C_UNK data_0211f860;

/* Switches to tab tabIndex (0 Interact, 1 Pockets, 2 Goals, 3 Relations, 4 Options): closes the old one and
 * requests the opening (+0x68 = 2). Refused if locked. */
extern "C" void GPMenu_CCore_SwitchTab(void *self, s32 tabIndex) {
    s32 markerIndex;
    void *marker;
    void *phoneSprite;
    void *ratarangSprite;
    void *oldButton;
    void *newButton;
    if (tabIndex == ((GPMenu_CCore *) self)->currentTab) {
        return;
    }
    if (((GPMenu_CCore *) self)->menuState != 0) {
        return;
    }
    if ((((GPMenu_CCore *) self)->lockMode != 0) &&
        (M2C_FIELD(M2C_FIELD(((u8 *) self + (tabIndex * 4)), void **, 0x34), u8 *, 8) != 0)) {
        return;
    }
    Bg_ClearLayerWithTile(1, 0);
    Bg_HideLayer(3);
    Bg_HideLayer(0);
    Bg_SetScroll(3, 0, 0);
    Bg_SetScroll(0, 0, 0);
    Screen_ClearDisplayBits(0xE000);
    ((GPMenu_CCore *) self)->portraitState      = 0;
    ((GPMenu_CCore *) self)->isRotatingImage    = 0;
    ((GPMenu_CCore *) self)->rotatingFrameReady = 0;
    ((VA *) (*(void **) ((u8 *) self + ((GPMenu_CCore *) self)->currentTab * 4 + 0x34)))->f6();
    oldButton                         = M2C_FIELD(((u8 *) self + (((GPMenu_CCore *) self)->currentTab * 4)), void **, 0x48);
    M2C_FIELD(oldButton, s32 *, 0x14) = (s32) ((M2C_FIELD(oldButton, s32 *, 0x14) & ~0xF000) | 0x1000);
    CActorSprite_SetResource(oldButton, &data_0211f858);
    CActorSprite_SetFrame(oldButton, (u8) M2C_FIELD(oldButton, u16 *, 0xA));
    newButton                         = M2C_FIELD(((u8 *) self + (tabIndex * 4)), void **, 0x48);
    M2C_FIELD(newButton, s32 *, 0x14) = (s32) ((M2C_FIELD(newButton, s32 *, 0x14) & ~0xF000) | 0x2000);
    CActorSprite_SetResource(newButton, &data_0211f860);
    CActorSprite_SetFrame(newButton, (u8) M2C_FIELD(newButton, u16 *, 0xA));
    ((GPMenu_CCore *) self)->currentTab = tabIndex;
    ((GPMenu_CCore *) self)->menuState  = 2;
    phoneSprite                         = ((GPMenu_CCore *) self)->phoneButton;
    M2C_FIELD(phoneSprite, s32 *, 4)    = (s32) (M2C_FIELD(phoneSprite, s32 *, 4) & ~1);
    ratarangSprite                      = ((GPMenu_CCore *) self)->ratarangButton;
    M2C_FIELD(ratarangSprite, s32 *, 4) = (s32) (M2C_FIELD(ratarangSprite, s32 *, 4) & ~1);
    markerIndex                         = *((M2C_UNK *) ((s8 *) &data_0211f844 + (tabIndex * 4)));
    if (markerIndex >= 0) {
        marker                      = M2C_FIELD(((u8 *) self + (markerIndex * 4)), void **, 0x5C);
        M2C_FIELD(marker, s32 *, 4) = (s32) (M2C_FIELD(marker, s32 *, 4) & ~1);
    }
}
