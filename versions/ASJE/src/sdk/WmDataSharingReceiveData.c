/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* DataShare_StoreStationBlock from https://github.com/sturmds/advance-wars-dual-strike-decomp
 * src/sdk/wm/data_share_store_station_block.c (license: CC0-1.0), reused by tools/donor_match.py */
typedef unsigned short u16;
typedef unsigned int u32;
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
typedef struct WMDataSet {
    u16 aidBitmap;
    u16 receivedBitmap;
    u16 data[508 / 2];
} WMDataSet;
typedef struct WMDataSharingInfo {
    WMDataSet ds[4];
    u16 seqNum[4];
    u16 writeIndex;
    u16 sendIndex;
    u16 readIndex;
    u16 aidBitmap;
    u16 dataLength;
    u16 stationNumber;
    u16 dataSetLength;
    u16 port;
    u16 doubleMode;
    u16 currentSeqNum;
    u16 state;
    u16 reserved[1];
} WMDataSharingInfo;
extern u16 *WmGetSharedDataAddress(WMDataSharingInfo *dsInfo, u16 aidBitmap, u16 *receiveBuf, u32 aid);
extern void WmDataSharingReceiveData(WMDataSharingInfo *dsInfo, u16 aid, u16 *data);
extern void MIi_CpuClear16(u16 data, void *dest, u32 size);
extern void MIi_CpuCopy16(const void *src, void *dest, u32 size);

/* Library function: stores the data received from a console in the data sharing. */
void WmDataSharingReceiveData(WMDataSharingInfo *dsInfo, u16 aid, u16 *data) {
    u16 aidBit = 1 << aid;

    if (dsInfo->aidBitmap & aidBit) {
        u16 *address;
        u16 writeIndex = dsInfo->writeIndex;
        int enabled;

        if ((dsInfo->ds[writeIndex].aidBitmap & aidBit) == 0) {
            if (dsInfo->doubleMode != 1) {
                return;
            }
            writeIndex = (writeIndex + 1) & (4 - 1);
            if ((dsInfo->ds[writeIndex].aidBitmap & aidBit) == 0) {
                return;
            }
        }
        address = WmGetSharedDataAddress(dsInfo, dsInfo->aidBitmap, dsInfo->ds[writeIndex].data, aid);
        if (data != ((void *) 0)) {
            MIi_CpuCopy16(data, address, dsInfo->dataLength);
        } else {
            volatile u16 zero = 0;
            MIi_CpuClear16(zero, address, dsInfo->dataLength);
        }
        enabled = OS_DisableInterrupts();
        dsInfo->ds[writeIndex].aidBitmap &= ~aidBit;
        dsInfo->ds[writeIndex].receivedBitmap |= aidBit;
        OS_RestoreInterrupts(enabled);
    }
}
