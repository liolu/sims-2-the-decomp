#include "m2c.h"
extern void *data_02139960;
extern s32 *data_02139964;
extern s32 *data_02139968;

/* Sets the current text file fileData: Huffman tree at +4 and offset table at the address given by its first word. */
s32 Text_SetTextFile(s32 *fileData) {
    s32 tableOffset;
    data_02139964 = fileData;
    tableOffset   = fileData[0];
    data_02139968 = (s32 *) ((u8 *) fileData + 4);
    data_02139960 = (void *) ((u8 *) fileData + tableOffset);
    return 0;
}
