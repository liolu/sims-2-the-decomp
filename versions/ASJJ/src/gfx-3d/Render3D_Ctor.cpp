/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Color {
    u16 r : 5;
    u16 g : 5;
    u16 b : 5;
    u16 a : 1;
    Color() {}
    void Init() {
        *(u16 *) this = 0xffff;
    }
    Color &operator=(const Color &c) {
        *(u16 *) this = *(const u16 *) &c;
        return *this;
    }
    Color(int r_, int g_, int b_) {
        r = r_;
        g = g_;
        b = b_;
        a = 0;
    }
};

struct Light {
    s32 x, y, z;
    Color color;
    u8 enabled;
    u8 pad;
    void Init() {
        x = 0;
        y = 0;
        z = 0;
        color.Init();
    }
};

struct Obj {
    u8 base[0x1b0];
    Color colors[8];
    Light lights[4];
    u8 pad200[0x780 - 0x200];
    u32 f780;
    u16 f784;
    u16 f786;
    u16 f788;
    u16 f78a;
    u16 f78c;
};

extern "C" {
extern s32 gFxZero;
extern Obj *gRenderer;
void *View3D_Ctor(void *);

/* Builds the global 3D engine gRenderer: default view, 8 edge colors (+0x1B0) and 4 colored lights (+0x1C0). */
Obj *Render3D_Ctor(Obj *renderer) {
    Color *edgeColor;
    Light *light;
    int i;

    View3D_Ctor(renderer);
    edgeColor = renderer->colors;
    do {
        edgeColor->Init();
    } while (++edgeColor != (Color *) renderer->lights);
    light = renderer->lights;
    do {
        light->Init();
    } while (++light != (Light *) renderer->pad200);
    gRenderer = renderer;
    for (i = 0; i < 8; i++) {
        renderer->colors[0] = Color(31, 31, 31);
    }
    renderer->colors[0]         = Color(31, 0, 0);
    renderer->colors[1]         = Color(0, 31, 0);
    renderer->colors[2]         = Color(0, 0, 31);
    renderer->lights[0].color   = Color(31, 0, 0);
    renderer->lights[0].x       = gFxZero;
    renderer->lights[0].y       = -0xfff;
    renderer->lights[0].z       = gFxZero;
    renderer->lights[0].enabled = 1;
    renderer->lights[1].color   = Color(0, 31, 0);
    renderer->lights[1].x       = gFxZero;
    renderer->lights[1].y       = gFxZero;
    renderer->lights[1].z       = 0xfff;
    renderer->lights[1].enabled = 1;
    renderer->lights[2].color   = Color(0, 0, 31);
    renderer->lights[2].x       = -0xb50;
    renderer->lights[2].y       = gFxZero;
    renderer->lights[2].z       = -0xb50;
    renderer->lights[2].enabled = 1;
    renderer->lights[3].color   = Color(31, 31, 4);
    renderer->lights[3].x       = 0xb50;
    renderer->lights[3].y       = gFxZero;
    renderer->lights[3].z       = -0xb50;
    renderer->lights[3].enabled = 1;
    renderer->f786              = 0;
    renderer->f786 &= ~8;
    renderer->f784 = 0;
    renderer->f788 = 0;
    renderer->f780 = 0;
    renderer->f78a = 0x1f;
    renderer->f78c = 0;
    return renderer;
}
}
