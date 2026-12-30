/* compiler: 1.2/sp2p3 */
typedef unsigned int u32;
typedef int s32;

extern s32 data_02138814;
extern u32 data_02145a90;
void MI_DmaCopy32Async(s32, u32, u32, u32, void *, s32);
void MIi_CpuCopy32(u32, u32, u32);

/* Library function: copies the colors of the 3D clear image to VRAM. */
void GX_LoadClearImageColor(u32 srcData, u32 size) {
    u32 v = data_02145a90;
    s32 h = data_02138814;
    if (h != -1) {
        MI_DmaCopy32Async(h, srcData, v, size, 0, 0);
        return;
    }
    MIi_CpuCopy32(srcData, v, size);
}
