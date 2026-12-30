/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    u16 x;
    s16 y;
} Pt;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} Rc;

/* Finds the first of the count rectangles of rects that contains point pt; writes its index into *outIndex, or -1
 * and returns 0. */
s32 Stylus_FindRect(s32 stylus, Pt pt, Rc *rects, s32 count, s32 *outIndex) {
    s32 i;
    s32 hit;
    u16 pointX;
    u16 pointTop;
    u16 left;
    u16 top;
    u16 width;
    u16 height;
    s32 pointY;
    pointY = pt.y;
    i      = 0;
    if (count != 0) {
        pointX   = pt.x;
        pointTop = (u16) pointY;
        do {
            height = rects->h;
            width  = rects->w;
            left   = rects->x;
            top    = rects->y;
            if (pointX >= left && pointX < left + width && pointTop >= top && pointTop < top + height) {
                hit = 1;
            } else {
                hit = 0;
            }
            if (hit != 0) {
                *outIndex = i;
                return 1;
            }
            count--;
            i++;
            rects++;
        } while (count != 0);
    }
    *outIndex = -1;
    return 0;
}
