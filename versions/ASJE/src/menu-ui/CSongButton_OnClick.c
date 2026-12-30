#include "m2c.h"

/* When the click is confirmed, marks the song as selected (+0x8E = 1); the button then stays pressed. */
void CSongButton_OnClick(void *self) {
    M2C_FIELD(self, s8 *, 0x8E) = 1;
}
