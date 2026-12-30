/* Library function: sets memory protection region 1. */
void OS_SetProtectionRegion1(void) {
    __asm__("mcr p15, 0, r0, c6, c1, 0" ::: "r0");
}
