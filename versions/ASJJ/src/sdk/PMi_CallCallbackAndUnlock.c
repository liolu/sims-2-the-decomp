/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_0214f630 from https://github.com/RonyxDumb/mkds src/arm9/0214f630_func_0214f630.c (license: none), reused
 * by tools/donor_match.py */
typedef unsigned long u32;
typedef int BOOL;
typedef void (*PMCallback)(u32 result, void *arg);
typedef struct {
    BOOL lock;
    PMCallback callback;
    void *callbackArg;
    void *work;
} PMiWork;
extern PMiWork gPmWork;

/* Library function: calls the pending callback with the result then releases the lock. */
void PMi_CallCallbackAndUnlock(u32 result) {
    PMCallback callback;
    void *arg;

    callback = gPmWork.callback;
    arg      = gPmWork.callbackArg;

    if (gPmWork.lock) {
        gPmWork.lock = 0;
    }

    if (callback) {
        gPmWork.callback = 0;
        (callback)(result, arg);
    }
}
