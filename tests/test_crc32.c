#include <stdio.h>
#include <stdint.h>

#include "crc32.h"

int main(void)
{
    const uint8_t test_data[] = "123456789";

    uint32_t result = crc32_compute(
        test_data,
        sizeof(test_data) - 1
    );

    printf("CRC32: %08X\n", (unsigned)result);

    if (result == 0xCBF43926)
    {
        printf("CRC32 test passed!\n");
    }
    else
    {
        printf("CRC32 test failed!\n");
        return 1;
    }

    return 0;
}