
#include <stdio.h>
#include <stdint.h>

#include "parser.h"
#include "protocol.h"

int main(void)
{
    uint8_t buffer[MAX_PACKET_SIZE];

    /* Open generated binary packet */
    FILE *file = fopen("telemetry.bin", "rb");

    if (file == NULL)
    {
        perror("Failed to open telemetry.bin");
        return 1;
    }

    /* Read packet into memory */
    size_t bytes_read = fread(
        buffer,
        1,
        sizeof(buffer),
        file
    );

    int read_error = ferror(file);
    fclose(file);

    if (read_error)
    {
        printf("Error while reading packet file.\n");
        return 1;
    }

    if (bytes_read == sizeof(buffer))
    {
        printf("Packet is too large or exceeds the buffer.\n");
        return 1;
    }

    printf("Bytes read: %zu\n", bytes_read);

    /* Structure to hold decoded telemetry */
    TelemetryPacket packet;

    /* Parse the packet */
    int result = parse_packet(buffer, bytes_read, &packet);

    if (result != 0)
    {
        printf("Packet validation failed!\n");
        return 1;
    }

    /* Display decoded information */
    printf("\n========== HERMES PACKET PARSER ==========\n");

    printf("Packet validation: SUCCESS\n");
    printf("Protocol Version  : %u\n", (unsigned)packet.version);
    printf("Message Type      : %u\n", (unsigned)packet.message_type);
    printf("Payload Length    : %u bytes\n", (unsigned)packet.payload_length);
    printf("Sequence Number   : %u\n", (unsigned)packet.sequence_number);
    printf("Timestamp         : %u\n", (unsigned)packet.timestamp);
    printf("Flags             : 0x%04X\n", (unsigned)packet.flags);

    printf("\n========== DECODED TELEMETRY =============\n");

    printf("Temperature       : %.2f C\n",
           packet.payload.temperature / 100.0);

    printf("Voltage           : %u mV\n",
           (unsigned)packet.payload.voltage);

    printf("Current           : %u mA\n",
           (unsigned)packet.payload.current);

    printf("Error Counter     : %u\n",
           (unsigned)packet.payload.error_counter);

    printf("==========================================\n");

    return 0;
}
