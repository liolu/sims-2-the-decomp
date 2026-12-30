/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK RomBin_Unload(u16);
M2C_UNK RomBin_Load(u16);
M2C_UNK Text_SetTextFile();
M2C_UNK OS_GetOwnerInfo(u8 *);
extern u16 gLanguageFiles[];
extern s8 data_0213de80;
extern u8 data_0213de84;

/* Picks the console language (English by default), loads its text file (table gLanguageFiles) and sets the
 * thousands separator. */
void Text_LoadLanguage(void) {
    u8 ownerInfo[0x50];
    u8 language;
    data_0213de84 = 6;
    OS_GetOwnerInfo(ownerInfo);
    language = ownerInfo[0];
    if (language == 0) {
        language = 1;
    }
    if ((s32) language >= 6) {
        language = 1;
    }
    if ((data_0213de84 != language) && (data_0213de84 != 6)) {
        RomBin_Unload(gLanguageFiles[data_0213de84]);
    }
    RomBin_Load(gLanguageFiles[language]);
    Text_SetTextFile();
    data_0213de84 = language;
    switch (*(volatile u8 *) &data_0213de84) {
        case 2:
            data_0213de80 = 0x20;
            return;
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
            data_0213de80 = 0x2E;
            break;
    }
}
