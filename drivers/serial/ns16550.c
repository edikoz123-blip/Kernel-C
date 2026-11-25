#include <drivers/serial.h>
#include <arch/archdep.h>
#include <osdef.h>
#include <mmref.h>

static volatile uintptr_t serial_address;

void serial_putc(c)
char c;
{
    MMWRITE8(serial_address, c);
}

void serial_init(void)
{
    serial_address = SERIAL_UART_ADDRESS;
}