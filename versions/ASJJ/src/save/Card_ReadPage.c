/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

typedef struct Layout0211e71c {
    u8 unk0[8];
    s32 width;
    s32 recordSize;
    u8 unk10[8];
} Layout0211e71c;

typedef struct Record0204e5ec {
    u8 unk0[0x18];
    s32 page;
} Record0204e5ec;

typedef struct Records0213d8bc {
    Record0204e5ec **records;
    u8 unk4[0x14];
} Records0213d8bc;

typedef struct Base0213d8c8 {
    s32 base;
    u8 unk4[0x14];
} Base0213d8c8;

typedef struct Layout0211e724 {
    s32 value;
    u8 unk4[0x14];
} Layout0211e724;

extern Layout0211e71c gCardPageTypes[];
extern Layout0211e724 data_0211e214[];
extern Records0213d8bc gCardPageRecords[];
extern Base0213d8c8 data_0213d3a8[];
void Card_ReadAsync(s32, s32, s32, s32, s32);
void Card_Read(s32, s32, s32);

/* Reads all the data of the page (type type, slot row, part col) into dest; async = asynchronous callback. */
void Card_ReadPage(s32 manager, s32 type, s32 row, s32 col, s32 dest, s32 async) {
    s32 offset                = 0;
    s32 size                  = data_0211e214[type].value - 0x14;
    Layout0211e71c *layout    = &gCardPageTypes[type];
    s32 base                  = data_0213d3a8[type].base;
    Record0204e5ec *pageEntry = gCardPageRecords[type].records[layout->width * row + col];
    s32 addr                  = offset + (pageEntry->page * layout->recordSize + base + 0x14);
    if (async) {
        Card_ReadAsync(addr, size, dest, async, 0);
    } else {
        Card_Read(addr, size, dest);
    }
}
