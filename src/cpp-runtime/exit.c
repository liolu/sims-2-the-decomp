/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK __exit(M2C_UNK);
M2C_UNK __destroy_global_chain();
extern M2C_UNK (*data_02149604)();
extern s32 data_0214960c;

/* MSL C library function: exits the program. */
void exit(M2C_UNK status) {
    if (data_0214960c == 0) {
        __destroy_global_chain();
        if (data_02149604 != NULL) {
            data_02149604();
            data_02149604 = NULL;
        }
    }
    __exit(status);
}
