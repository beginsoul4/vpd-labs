#include "../../device.h"

extern unsigned long internal;

int main(void)
{
    device_tick();
    return internal == 1 ? 0 : 1;
}
