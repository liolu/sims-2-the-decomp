/* compiler: 1.2/sp2p3  */
/* func_02011648 from children-of-mana/src/auto/func_02011648.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK Mem_Delete(M2C_UNK **);
extern M2C_UNK StdTypeInfo_BaseDtor();
extern M2C_UNK ClassTypeInfo_vtable;

/* Deleting destructor of the type description of a class without parent (ClassTypeInfo_vtable). */
M2C_UNK **ClassTypeInfo_DeletingDtor(M2C_UNK **self) {
    *self = &ClassTypeInfo_vtable;
    StdTypeInfo_BaseDtor();
    Mem_Delete(self);
    return self;
}
