/* compiler: 1.2/sp2p3  */
/* func_0204c5a4 from sims-2-the/src/auto/func_0204c5a4.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2(void *);
};
extern "C" {
extern s32 FX_Div(s32, s32);
extern u8 gRoomLights[];
extern u8 data_0213d64c;

/* Builds a light: position +0, color +0xC, outer radius +0x18, inner radius +0x1C and their inverses; refused
 * beyond 26. */
void *Light_Ctor(void *arg0, void *arg1, void *color, volatile s32 outerRadius, volatile s32 innerRadius, ...) {
    volatile s32 frame[14];
    u8 *p = (u8 *) arg0;
    s32 a, g, h;

    *(s32 *) (p + 0)    = 0;
    *(s32 *) (p + 4)    = 0;
    *(s32 *) (p + 8)    = 0;
    *(s32 *) (p + 0xc)  = 0;
    *(s32 *) (p + 0x10) = 0;
    *(s32 *) (p + 0x14) = 0;
    if (data_0213d64c > 0x19) {
        return arg0;
    }
    a                   = *(s32 *) ((u8 *) arg1 + 0);
    frame[5]            = a;
    *(s32 *) (p + 0)    = a;
    a                   = *(s32 *) ((u8 *) arg1 + 4);
    frame[6]            = a;
    *(s32 *) (p + 4)    = a;
    a                   = *(s32 *) ((u8 *) arg1 + 8);
    frame[7]            = a;
    *(s32 *) (p + 8)    = a;
    a                   = *(s32 *) ((u8 *) color + 0);
    frame[8]            = a;
    *(s32 *) (p + 0xc)  = a;
    a                   = *(s32 *) ((u8 *) color + 4);
    frame[9]            = a;
    *(s32 *) (p + 0x10) = a;
    a                   = *(s32 *) ((u8 *) color + 8);
    frame[10]           = a;
    *(s32 *) (p + 0x14) = a;
    *(s32 *) (p + 0x18) = outerRadius;
    *(s32 *) (p + 0x1c) = innerRadius;
    g                   = FX_Div(0x1000, outerRadius);
    frame[0]            = g;
    frame[3]            = g;
    *(s32 *) (p + 0x20) = g;
    h                   = *(s32 *) (p + 0x1c);
    frame[11]           = h;
    a                   = *(s32 *) (p + 0x18) - h;
    frame[2]            = a;
    frame[12]           = a;
    g                   = FX_Div(0x1000, a);
    frame[1]            = g;
    frame[4]            = g;
    *(s32 *) (p + 0x24) = g;
    ((VA *) gRoomLights)->f2(arg0);
    data_0213d64c++;
    return arg0;
}
}
