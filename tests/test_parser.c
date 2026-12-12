
#include <stdio.h>
#include <stdint.h>

#include "parser.h"

int main(void)
{
    /* Test 16-bit decoding */
    uint8_t data16[] = {0x88, 0x13};

    size_t offset = 0;

    uint16_t voltage = read_u16_le(data16, &offset);

    printf("Decoded voltage: %u\n", (unsigned)voltage);

    /* Test 32-bit decoding */
    uint8_t data32[] = {0x10, 0x9A, 0x10, 0x67};

    offset = 0;

    uint32_t timestamp = read_u32_le(data32, &offset);

    printf("Decoded timestamp: %u\n", (unsigned)timestamp);

    return 0;
}
