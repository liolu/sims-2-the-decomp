/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213daec;
extern u8 data_0213dae8;
extern u16 gLanguageFiles[];
M2C_UNK RomBin_Unload(u16);
M2C_UNK RomBin_Load(u16);
M2C_UNK Text_SetTextFile();
M2C_UNK OS_GetOwnerInfo(u8 *);

/* Picks the console language (English by default), loads its text file (table gLanguageFiles) and sets the
 * thousands separator. */
void Text_LoadLanguage(void) {
    u8 ownerInfo[0x50];
    s32 var_r4;
    data_0213daec = 1;
    OS_GetOwnerInfo(ownerInfo);
    var_r4 = ownerInfo[0];
    if (var_r4 != 0) {
        var_r4 = 0;
    }
    if (var_r4 >= 1) {
        var_r4 = 0;
    }
    if ((data_0213daec != var_r4) && (data_0213daec != 1)) {
        RomBin_Unload(gLanguageFiles[data_0213daec]);
    }
    RomBin_Load(gLanguageFiles[var_r4]);
    Text_SetTextFile();
    data_0213daec = var_r4;
    data_0213dae8 = 0x2C;
}
