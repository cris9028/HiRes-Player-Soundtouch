// cpu_detect stub for Android/ARM — no x86 SIMD extensions available
#include "cpu_detect.h"

static uint _dwDisabledISA = 0;

uint detectCPUextensions(void)
{
    return 0; // no MMX/SSE/3DNow on ARM
}

void disableExtensions(uint wDisableMask)
{
    _dwDisabledISA = wDisableMask;
}
