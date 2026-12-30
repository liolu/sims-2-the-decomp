/* compiler: 1.2/sp2p3 */
typedef void (*cb)(void);
extern cb ARM9_CTOR_START[];

/* MSL C/C++ runtime function that runs the static initializers. */
void __call_static_initializers(void) {
    cb *callbacks = ARM9_CTOR_START;
    while (callbacks != 0 && *callbacks != 0) {
        (*callbacks)();
        callbacks++;
    }
}
