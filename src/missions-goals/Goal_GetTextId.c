/* compiler: 1.2/sp2p3  */
#include "m2c.h"

/* Returns the text id of goal goal: 0x65B + goal (0x65B = "Check out the HOTEL..."). */
s32 Goal_GetTextId(s32 arg0, s32 goal) {
    return goal + 0x65B;
}
