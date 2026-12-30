/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *data;
    u8 kind;
} Ent8;
typedef struct {
    u8 *data;
    u8 *str;
    u8 kind;
} Ent12;
typedef struct {
    void *list;
    u16 a;
    u16 cnt;
} Grp;
typedef struct {
    u8 pad0[0xC];
    u8 *top;
} Heap;
typedef struct {
    u8 pad0[2];
    u8 n2;
    u8 n3;
    u8 n4;
    u8 n5;
    u8 n6;
    u8 pad7;
    u16 off8;
    u16 offA;
    u16 offC;
    u16 offE;
    u8 body[1];
} Src;
typedef struct {
    Heap *heap;
    Grp *grps;
    void *f8;
    Ent8 *entsC;
    Ent8 *ents10;
    Ent12 *ents14;
    u16 cnt18;
    u16 cnt1A;
    u16 cnt1C;
    u16 cnt1E;
    u16 cnt20;
} Obj;

extern void *__cxa_vec_newinit(void *, s32, s32, s32, void *, void *);
extern void ScriptGroup_Load(Grp *, Heap *, u32, u8 *);
extern void ScriptSet_LoadScripts(Obj *, Heap *, Src *);
extern void ScriptGroup_Ctor(void);
extern void ScriptGroup_Dtor(void);
extern void CameraPath_Ctor(void);
extern void CameraPath_Dtor(void);
extern void ScriptSet_DataEntryCtor(void);
extern void ScriptSet_DataEntryDtor(void);
extern void ScriptSet_EntryCtor(void);
extern void ScriptSet_EntryDtor(void);

/* Reads a room script set from fileData: spawn groups, scripts, camera paths and other tables, into the buffer
 * scriptHeap. */
void ScriptSet_Load(Obj *scriptSet, Heap *scriptHeap, Src *fileData) {
    scriptSet->heap  = scriptHeap;
    scriptSet->cnt18 = fileData->n2;
    scriptSet->cnt1A = fileData->n3;
    scriptSet->cnt1E = fileData->n6;
    scriptSet->cnt1C = fileData->n4;
    scriptSet->cnt20 = fileData->n5;
    if (scriptSet->cnt18 != 0) {
        u8 *p;
        u16 i;
        scriptSet->grps = (Grp *) __cxa_vec_newinit(scriptHeap->top, scriptSet->cnt18, 8, 8, (void *) ScriptGroup_Ctor,
                                                    (void *) ScriptGroup_Dtor);
        scriptHeap->top += scriptSet->cnt18 * 8 + 8;
        p = fileData->body;
        for (i = 0; i < scriptSet->cnt18; i++) {
            ScriptGroup_Load(&scriptSet->grps[i], scriptHeap, i, p);
            p += *(u16 *) p;
        }
    }
    ScriptSet_LoadScripts(scriptSet, scriptHeap, fileData);
    if (scriptSet->cnt1E != 0) {
        u16 *offsets;
        u8 *kinds;
        u16 i;
        scriptSet->ents10 = (Ent8 *) __cxa_vec_newinit(scriptHeap->top, scriptSet->cnt1E, 8, 8, (void *) CameraPath_Ctor,
                                                       (void *) CameraPath_Dtor);
        scriptHeap->top += scriptSet->cnt1E * 8 + 8;
        offsets = (u16 *) (fileData->body + fileData->offE);
        kinds   = (u8 *) (offsets + scriptSet->cnt1E);
        for (i = 0; i < scriptSet->cnt1E; i++) {
            u8 *d       = (u8 *) offsets + offsets[i];
            Ent8 *entry = &scriptSet->ents10[i];
            entry->kind = kinds[i];
            entry->data = d;
        }
    }
    if (scriptSet->cnt1C != 0) {
        u16 *offsets;
        u8 *kinds;
        u16 i;
        scriptSet->entsC = (Ent8 *) __cxa_vec_newinit(scriptHeap->top, scriptSet->cnt1C, 8, 8,
                                                      (void *) ScriptSet_DataEntryCtor, (void *) ScriptSet_DataEntryDtor);
        scriptHeap->top += scriptSet->cnt1C * 8 + 8;
        offsets = (u16 *) (fileData->body + fileData->offA);
        kinds   = (u8 *) (offsets + scriptSet->cnt1C);
        for (i = 0; i < scriptSet->cnt1C; i++) {
            u8 *d       = (u8 *) offsets + offsets[i];
            Ent8 *entry = &scriptSet->entsC[i];
            entry->kind = kinds[i];
            entry->data = d;
        }
    }
    if (scriptSet->cnt20 != 0) {
        u8 *p;
        u16 i;
        scriptSet->ents14 = (Ent12 *) __cxa_vec_newinit(scriptHeap->top, scriptSet->cnt20, 12, 8, (void *) ScriptSet_EntryCtor,
                                                        (void *) ScriptSet_EntryDtor);
        scriptHeap->top += scriptSet->cnt20 * 12 + 8;
        p = fileData->body + fileData->offC;
        for (i = 0; i < scriptSet->cnt20; i++) {
            u8 *d        = p + p[2];
            Ent12 *entry = &scriptSet->ents14[i];
            entry->kind  = p[3];
            entry->data  = p;
            entry->str   = d;
            p += *(u16 *) p;
        }
    }
}
