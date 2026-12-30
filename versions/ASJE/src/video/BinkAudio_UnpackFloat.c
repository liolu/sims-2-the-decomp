/* compiler: 1.2/sp3 */
#include "m2c.h"
s32 _fflt(s32);
s32 _fmul(s32, s32);
s32 _fsub(s32, s32);
extern u8 data_02138698;

/* Converts mantissa 29-bit value of the audio stream (5 exponent bits, 23 mantissa bits, 1 sign bit) to mantissa
 * floating point number. */
s32 BinkAudio_UnpackFloat(s32 packed) {
    s32 mantissa;
    s32 value;

    mantissa = _fflt((u32) (packed & ~0x10000000) >> 5);
    value    = _fmul(mantissa, ((s32 *) &data_02138698)[packed & 31]);
    if ((packed & 0x10000000) != 0) {
        value = _fsub(0, value);
    }
    return value;
}
