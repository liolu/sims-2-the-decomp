/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02148538 from https://github.com/RonyxDumb/mkds src/arm9/02148538_func_02148538.c (license: none), reused by
 * tools/donor_match.py */
typedef signed short int s16;
typedef signed long s32;
typedef s32 fx32;
typedef s16 fx16;
extern fx16 FX_Atan2(fx32 y, fx32 x);
extern fx32 FX_Div(fx32 numer, fx32 denom);
extern const fx16 data_0212ee60[128 + 1];

/* Library function (fixed point): angle of the vector (x, y), y first, using a table. */
#pragma thumb off
fx16 FX_Atan2(fx32 y, fx32 x) {
    fx32 dividend, divisor, baseAngle;
    int isAdded;

    if (y > 0) {
        if (x > 0) {
            if (x > y) {
                dividend  = y;
                divisor   = x;
                baseAngle = 0;
                isAdded   = 1;
            } else if (x < y) {
                dividend  = x;
                divisor   = y;
                baseAngle = 6434;
                isAdded   = 0;
            } else {
                return (fx16) 3217;
            }
        } else if (x < 0) {
            x = -x;
            if (x < y) {
                dividend  = x;
                divisor   = y;
                baseAngle = 6434;
                isAdded   = 1;
            } else if (x > y) {
                dividend  = y;
                divisor   = x;
                baseAngle = 12868;
                isAdded   = 0;
            } else {
                return (fx16) 9651;
            }
        } else {
            return (fx16) 6434;
        }
    } else if (y < 0) {
        y = -y;
        if (x < 0) {
            x = -x;
            if (x > y) {
                dividend  = y;
                divisor   = x;
                baseAngle = -12868;
                isAdded   = 1;
            } else if (x < y) {
                dividend  = x;
                divisor   = y;
                baseAngle = -6434;
                isAdded   = 0;
            } else {
                return (fx16) -9651;
            }
        } else if (x > 0) {
            if (x < y) {
                dividend  = x;
                divisor   = y;
                baseAngle = -6434;
                isAdded   = 1;
            } else if (x > y) {
                dividend  = y;
                divisor   = x;
                baseAngle = 0;
                isAdded   = 0;
            } else {
                return (fx16) -3217;
            }
        } else {
            return (fx16) -6434;
        }
    } else {
        if (x >= 0) {
            return 0;
        } else {
            return (fx16) 12868;
        }
    }

    if (divisor == 0) {
        return 0;
    }
    if (isAdded) {
        return (fx16) (baseAngle + data_0212ee60[FX_Div(dividend, divisor) >> 5]);
    } else {
        return (fx16) (baseAngle - data_0212ee60[FX_Div(dividend, divisor) >> 5]);
    }
}
