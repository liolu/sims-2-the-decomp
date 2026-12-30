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
    virtual void f7();
    virtual void f8();
    virtual void f9(s32 a);
};

extern "C" {

typedef struct {
    u16 v;
} W16;
typedef struct {
    s32 v;
} W32;
typedef struct {
    u16 a, b;
} S16;
typedef struct {
    u8 a, b, c, d;
} S8;

extern u8 data_ov001_0214b0f4;
extern u8 data_ov001_0214b100;
extern u8 data_ov001_0214b0fc;
extern u8 data_ov001_0214b0f8;
extern u8 *gState;
extern u8 CActorStylusPushbutton_vtable;
extern u8 data_ov001_0214b104;

void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, W16);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, S16, S8, s32);
void Bg_LoadFileWithControl(W16, s32, s32, s32, s32, s32, s32, S16, S8, s32);
void Bg_ClearLayerWithTile(s32, s32);
void Text_SetLayer(W16);
void Text_SetFont(s32, s32, s32);
u8 *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
void Bg_ClearMapRect(s32, s32, s32, s32, s32);
void Text_SetFirstNumber(s32);
u8 *Mem_New(s32, s32, s32);
void IActorStylus_Ctor(u8 *, s32);
void IActorStylus_SetRegionCircle(u8 *, W32);
void CBuildMenu_BuildRoomList(u8 *);
void CBuildMenu_ShowRoomList(u8 *);

/* Opens the construction menu: loads backgrounds 0x3C7 to 0x3C9, shows the money (text 0x95B), creates the exit
 * button and the room list. */
void CBuildMenu_Start(u8 *self) {
    u8 frame[0x30];
    u8 *pb;
    u16 *ph;
    u8 *button;

    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(3, *(W16 *) &data_ov001_0214b0f4);
    pb    = frame + 0x1c;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) (frame + 0x18);
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(3, 0x3C9, 1, 0, 0, 0, *(S16 *) (frame + 0x18), *(S8 *) (frame + 0x1c), 0);
    pb    = frame + 0x24;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) (frame + 0x20);
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFileWithControl(*(W16 *) &data_ov001_0214b100, 0x3C8, 1, 0, 0, 0, 0, *(S16 *) (frame + 0x20),
                           *(S8 *) (frame + 0x24), 0);
    pb    = frame + 0x2c;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) (frame + 0x28);
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFileWithControl(*(W16 *) &data_ov001_0214b0fc, 0x3C7, 1, 0, 0, 0, 0, *(S16 *) (frame + 0x28),
                           *(S8 *) (frame + 0x2c), 0);
    *(u16 *) frame = *(u16 *) &data_ov001_0214b0f8;
    Bg_SetControl(0, *(W16 *) frame);
    Bg_ClearLayerWithTile(0, 0);
    Text_SetLayer(*(W16 *) frame);
    Text_SetFont(3, 0, 0);
    Text_DrawLine(1, 0x80, 0xB, Text_GetString(0x95A), 1);
    Bg_ClearMapRect(0, 4, 4, 0x18, 2);
    Text_SetFirstNumber(*(s32 *) (gState + 0x2000 + 0xF60));
    Text_DrawLine(0x40, 0x80, 0x24, Text_GetString(0x95B), 1);
    button = Mem_New(0xA0, 0, 4);
    if (button != 0) {
        IActorStylus_Ctor(button, 0);
        *(u8 **) button          = &CActorStylusPushbutton_vtable;
        *(u8 **) (button + 0x90) = &data_ov001_0214b104;
        *(s32 *) (button + 0x94) = 0;
        *(s32 *) (button + 0x98) = 0;
        button[0x9C]             = 1;
        button[0x9D]             = 0;
        ((VA *) button)->f9(button[0x9D]);
    }
    ((CBuildMenu *) self)->exitButton                   = button;
    *(s32 *) (frame + 4)                                = 0xEB000;
    *(s32 *) (frame + 16)                               = 0xEB000;
    *(s32 *) (((CBuildMenu *) self)->exitButton + 0x50) = 0xEB000;
    *(s32 *) (frame + 8)                                = 0xAB000;
    *(s32 *) (frame + 20)                               = 0xAB000;
    *(s32 *) (((CBuildMenu *) self)->exitButton + 0x54) = 0xAB000;
    *(s32 *) (frame + 12)                               = 0x10000;
    IActorStylus_SetRegionCircle(((CBuildMenu *) self)->exitButton, *(W32 *) (frame + 12));
    CBuildMenu_BuildRoomList(self);
    CBuildMenu_ShowRoomList(self);
}
}
