
typedef unsigned char u8;
typedef unsigned long u32;
typedef struct {
    u8 unk0[5];
    u8 flag : 1;
} UnkStruct;

/* Library function: tells whether a GBA cartridge was found at initialization. */
u32 CTRDGi_IsAgbCartridgeAtInit(void) {
    UnkStruct *p = (UnkStruct *) 0x027FFC30;
    return p->flag;
}
