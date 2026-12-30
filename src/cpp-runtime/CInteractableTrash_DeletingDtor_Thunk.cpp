/* compiler: 1.2/sp2p3 */
/* thunkobj: CInteractableTrash_DeletingDtor_Thunk -> CInteractableTrash_DeletingDtor */
/* CInteractableTrash_DeletingDtor_Thunk: this-adjusting thunk (this -= 76) of the override CInteractableTrash_DeletingDtor in
   the vtable of the second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in
   its own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void CInteractableTrash_DeletingDtor(void);

struct ThunkB0_CInteractableTrash_DeletingDtor_Thunk {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_CInteractableTrash_DeletingDtor_Thunk {
    virtual void Target();
};
struct Thunk_CInteractableTrash_DeletingDtor_Thunk : ThunkB0_CInteractableTrash_DeletingDtor_Thunk,
                                                     ThunkB1_CInteractableTrash_DeletingDtor_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_CInteractableTrash_DeletingDtor_Thunk::Key() {}
