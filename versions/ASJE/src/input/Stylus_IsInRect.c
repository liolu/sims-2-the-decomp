/* compiler: 1.2/sp2p3 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

/* Returns 1 if the stylus is inside rectangle rect (left, top, width, height as u16); a non-zero usePrevious tests
 * the previous position. */
s32 Stylus_IsInRect(u8 *stylus, u16 *rect, s32 usePrevious, s32 sampleIndex) {
    s32 result;
    s32 index;
    u8 *sample;
    u32 touchX;
    u32 touchY;
    u16 left;
    u16 top;
    u16 width;
    u16 height;

    if (usePrevious != 0) {
        index = stylus[0x55] - 1;
        if (index < 0) {
            index += 5;
        }
        sample = stylus + index * 2;
        if (sample[0x4A] != 0xFF) {
            touchX = sample[0x4A];
            touchY = sample[0x4B];
        }
    } else {
        touchX = *(u16 *) (stylus + sampleIndex * 8 + 0x2A);
        touchY = *(u16 *) (stylus + sampleIndex * 8 + 0x2C);
    }
    left   = rect[0];
    height = rect[3];
    width  = rect[2];
    top    = rect[1];
    if (touchX >= left && (s32) touchX < (s32) (left + width) && touchY >= top && (s32) touchY < (s32) (top + height)) {
        result = 1;
    } else {
        result = 0;
    }
    if (result != 0) {
        return 1;
    }
    return 0;
}
