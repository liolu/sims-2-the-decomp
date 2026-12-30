/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Div(s32 num, s32 den);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Range {
    Fx32 min;
    Fx32 max;
    const Fx32 &Min() const {
        return min;
    }
    const Fx32 &Max() const {
        return max;
    }
    Fx32 Ratio(Fx32 x) const {
        return (x - Min()) / (Max() - Min());
    }
    Fx32 Lerp(const Fx32 &t) const {
        return t * (Max() - Min()) + Min();
    }
};

struct Slider {
    u8 pad0[0x50];
    Fx32 x; /* 0x50 */
    Fx32 y; /* 0x54 */
    u8 pad58[0x28];
    Fx32 touchX; /* 0x80 */
    Fx32 touchY; /* 0x84 */
    u8 pad88[8];
    Fx32 ratio;   /* 0x90 */
    Range rangeX; /* 0x94 */
    Range rangeY; /* 0x9c */
    Fx32 grab;    /* 0xa4 */
    u8 flags;     /* 0xa8 */
    void UpdateRatio(Fx32 p) {
        if (flags & 1) {
            ratio = (p - rangeY.Min()) / (rangeY.Max() - rangeY.Min());
        } else {
            ratio = (p - rangeX.Min()) / (rangeX.Max() - rangeX.Min());
        }
    }
};

/* Moves the slider with the stylus within the limits of its track and recomputes its ratio (+0x90) from 0 to
 * 0x1000. */
extern "C" void IActorStylusSlider_Drag(Slider *slider) {
    if (slider->flags & 1) {
        Fx32 y = slider->touchY + slider->grab;
        if (y > slider->rangeY.Max()) {
            y = slider->rangeY.Max();
        } else if (y < slider->rangeY.Min()) {
            y = slider->rangeY.Min();
        }
        slider->y = y;
        slider->UpdateRatio(y);
        if (slider->flags & 2) {
            slider->x = slider->rangeX.Lerp(slider->ratio) + Fx32(0x800);
        }
    } else {
        Fx32 x = slider->touchX + slider->grab;
        if (x > slider->rangeX.Max()) {
            x = slider->rangeX.Max();
        } else if (x < slider->rangeX.Min()) {
            x = slider->rangeX.Min();
        }
        slider->x = x;
        slider->UpdateRatio(x);
        if (slider->flags & 2) {
            slider->y = slider->rangeY.Lerp(slider->ratio) + Fx32(0x800);
        }
    }
}
