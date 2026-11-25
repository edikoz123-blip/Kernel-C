#include <osdef.h>
#include <mmref.h>
#include <drivers/serial.h>

void kernel_start(dtb, hartid)
void *dtb;
uint32_t hartid;
{
    serial_init();
    
    while (1)
        serial_putc('a');
}