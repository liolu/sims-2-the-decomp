/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Layout0211e724 {
    s32 value;
    u8 unk4[0x14];
} Layout0211e724;

typedef struct Record0204df34 {
    u8 unk0[0x10];
    u16 checksum;
} Record0204df34;

typedef struct Records0213d8bc {
    Record0204df34 **records;
    u8 unk4[0x14];
} Records0213d8bc;

extern Layout0211e724 data_0211e724[];
extern Layout0211e724 data_0211e728[];
extern Records0213d8bc gCardPageRecords[];

/* Returns 1 if the checksum of the data data matches that of the page of type type, slot row, part col. */
s32 Card_IsPageDataUnchanged(s32 manager, s32 type, s32 row, s32 col, u16 *data) {
    s32 count;
    u16 sum;
    s32 width = data_0211e724[type].value;
    col += width * row;
    count = (data_0211e728[type].value - 0x14) >> 1;
    sum   = 0;
    while (count--) {
        sum += *data++;
    }
    sum = -sum;
    return sum - gCardPageRecords[type].records[col]->checksum == 0;
}
