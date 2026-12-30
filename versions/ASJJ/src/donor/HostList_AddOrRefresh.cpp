/* compiler: 1.2/sp2p3  */
/* func_020c4798 from sims-2-the/src/auto/func_020c4798.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;
typedef unsigned long u32;
struct Data {
    u32 x0;
    char name[12];
    u8 rest[0xb0];
};
struct Entry {
    Data d;
    s32 timer;
};
class Alloc {};
struct EntryVec;
extern "C" {
extern int memcmp(const void *, const void *, int);
extern void *__copy_mem(void *, const void *, u32);
extern void HostList_PushBackGrow(EntryVec *, const Entry &, Alloc);
}
struct EntryVec {
    Entry *data;
    u32 count, cap;

    Alloc get_alloc() const {
        return Alloc();
    }

    Entry *begin() {
        return data;
    }

    Entry *end() {
        return data + count;
    }

    void grow(const Entry &x) {
        HostList_PushBackGrow(this, x, Alloc());
    }

    void push_back(const Entry &x) {
        Alloc a = get_alloc();
        (void) a;
        if (count < cap) {
            ++count;
            data[count - 1] = x;
        } else {
            grow(x);
        }
    }
};
extern "C" {
extern EntryVec gHostList;

/* Adds a found host (0xC0-byte description) to gHostList, or extends an already known one back to 90 frames. */
void HostList_AddOrRefresh(const Data *hostInfo) {
    Entry *entry;
    Entry *end;
    Entry newEntry;
    for (entry = gHostList.begin(), end = gHostList.end(); entry != end; entry++) {
        if (memcmp(entry->d.name, hostInfo->name, 12) == 0) {
            entry->timer = 90;
            return;
        }
    }
    __copy_mem(&newEntry.d, hostInfo, sizeof(Data));
    newEntry.timer = 90;
    gHostList.push_back(newEntry);
}
}
