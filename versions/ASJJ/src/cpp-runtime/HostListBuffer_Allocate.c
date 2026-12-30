/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 Mem_NewDefault(s32);
M2C_UNK abort();
M2C_UNK printf(M2C_UNK *, M2C_UNK *);
extern M2C_UNK data_021312a0;
extern M2C_UNK data_021359ec;
extern M2C_UNK data_02135a00;

/* Allocates an array of capacity elements of 0xC4 bytes; stops the program if memory is lacking. */
void HostListBuffer_Allocate(void *buffer, u32 capacity) {
    s32 temp_r0;

    if (capacity > 0x014E5E0AU) {
        printf(&data_021312a0, &data_021359ec);
        abort();
    }
    temp_r0 = Mem_NewDefault(capacity * 0xC4);
    if (temp_r0 == 0) {
        printf(&data_021312a0, &data_02135a00);
        abort();
    }
    M2C_FIELD(buffer, s32 *, 0) = temp_r0;
    M2C_FIELD(buffer, u32 *, 8) = capacity;
}
