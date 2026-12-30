/* compiler: 1.2/sp2p3  */
/* func_0200f390 from children-of-mana/src/auto/func_0200f390.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK Mem_Delete();
extern M2C_UNK StdTypeInfo_vtable;

/* Deleting destructor of std::type_info: puts back the StdTypeInfo_vtable virtual table, then frees the object
 * with Mem_Delete. */
M2C_UNK **StdTypeInfo_DeletingDtor(M2C_UNK **self) {
    *self = &StdTypeInfo_vtable;
    Mem_Delete();
    return self;
}
