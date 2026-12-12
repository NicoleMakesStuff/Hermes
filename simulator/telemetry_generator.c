
#include <stdio.h>
#include <stdint.h>

#include "protocol.h"
#include "crc32.h"

/*
 * Write a 16-bit integer in little-endian format.
 */
void write_u16_le(uint8_t *buffer, size_t *offset, uint16_t value)
{
    buffer[(*offset)++] = value & 0xFF;
    buffer[(*offset)++] = (value >> 8) & 0xFF;
}

/*
 * Write a 32-bit integer in little-endian format.
 */
void write_u32_le(uint8_t *buffer, size_t *offset, uint32_t value)
{
    buffer[(*offset)++] = value & 0xFF;
    buffer[(*offset)++] = (value >> 8) & 0xFF;
    buffer[(*offset)++] = (value >> 16) & 0xFF;
    buffer[(*offset)++] = (value >> 24) & 0xFF;
}

int main(void)
{
    uint8_t packet[MAX_PACKET_SIZE] = {0};
    size_t offset = 0;

    /* Header */

    packet[offset++] = MAGIC_1;
    packet[offset++] = MAGIC_2;

    packet[offset++] = PROTOCOL_VERSION;
    packet[offset++] = MESSAGE_TYPE_TELEMETRY;

    write_u16_le(packet, &offset, TELEMETRY_PAYLOAD_SIZE);

    write_u32_le(packet, &offset, 21);          // Sequence number
    write_u32_le(packet, &offset, 1730250000);  // Timestamp

    write_u16_le(packet, &offset, 0x0003);      // Flags

    /* Payload */

    write_u16_le(packet, &offset, 2500);        // Temperature
    write_u16_le(packet, &offset, 5000);        // Voltage
    write_u16_le(packet, &offset, 1000);        // Current
    write_u32_le(packet, &offset, 4);           // Error counter

    /* Calculate CRC over header and payload */
    uint32_t checksum = crc32_compute(packet, offset);

    /* Append CRC in little-endian format */
    write_u32_le(packet, &offset, checksum);

    /* Write packet to binary file */

    FILE *file = fopen("telemetry.bin", "wb");

    if (file == NULL)
    {
        perror("Failed to create telemetry.bin");
        return 1;
    }

    size_t written = fwrite(packet, 1, offset, file);

    if (written != offset)
    {
        perror("Failed to write packet");
        fclose(file);
        return 1;
    }

    fclose(file);

    /* Display generated packet */

    printf("========== HERMES PACKET GENERATOR ==========\n");

    printf("Packet generated successfully!\n");
    printf("Total packet size: %zu bytes\n", offset);

    printf("\nPacket bytes:\n");

    for (size_t i = 0; i < offset; i++)
    {
        printf("%02X ", packet[i]);

        if ((i + 1) % 8 == 0)
        {
            printf("\n");
        }
    }

    printf("\n=============================================\n");

    return 0;
}
