/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"
M2C_UNK RomBin_Unload(u16);
M2C_UNK RomBin_Load(u16);
M2C_UNK Text_SetTextFile();
M2C_UNK OS_GetOwnerInfo(u8 *);

/* Picks the console language (English by default), loads its text file (table gLanguageFiles) and sets the
 * thousands separator. */
void Text_LoadLanguage(void) {
    u8 ownerInfo[0x50];
    s32 language;
    data_0213dfc4 = 6;
    OS_GetOwnerInfo(ownerInfo);
    language = ownerInfo[0];
    if (language == 0) {
        language = 1;
    }
    if (language >= 6) {
        language = 1;
    }
    if ((data_0213dfc4 != language) && (data_0213dfc4 != 6)) {
        RomBin_Unload(gLanguageFiles[data_0213dfc4]);
    }
    RomBin_Load(gLanguageFiles[language]);
    Text_SetTextFile();
    data_0213dfc4 = language;
    switch (data_0213dfc4) {
        case 2:
            data_0213dfc0 = 0x20;
            return;
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
            data_0213dfc0 = 0x2E;
            break;
    }
}
