
#include <stdio.h>

#include "telemetry.h"
#include "protocol.h"

int main(void)
{
    /* Create a telemetry packet */
    TelemetryPacket packet;

    /* Fill in packet header information */
    packet.version = PROTOCOL_VERSION;
    packet.message_type = MESSAGE_TYPE_TELEMETRY;
    packet.payload_length = TELEMETRY_PAYLOAD_SIZE;
    packet.sequence_number = 21;
    packet.timestamp = 1730250000;
    packet.flags = 0x0003;

    /* Fill in sensor measurements */
    packet.payload.temperature = 2500;
    packet.payload.voltage = 5000;
    packet.payload.current = 1000;
    packet.payload.error_counter = 4;

    /* Print packet information */
    printf("========== HERMES TELEMETRY ==========\n");

    printf("Protocol Version : %u\n", packet.version);
    printf("Message Type     : %u\n", packet.message_type);
    printf("Payload Length   : %u bytes\n", packet.payload_length);
    printf("Sequence Number  : %u\n", packet.sequence_number);
    printf("Timestamp        : %u\n", packet.timestamp);
    printf("Flags            : 0x%04X\n", packet.flags);

    printf("\n========== SENSOR DATA ================\n");

    printf("Temperature      : %.2f C\n",
           packet.payload.temperature / 100.0);

    printf("Voltage          : %u mV\n",
           packet.payload.voltage);

    printf("Current          : %u mA\n",
           packet.payload.current);

    printf("Error Counter    : %u\n",
           packet.payload.error_counter);

    printf("=======================================\n");

    printf("\n========== SIZE CHECK ================\n");

printf("Temperature size : %zu bytes\n",
       sizeof(packet.payload.temperature));

printf("Voltage size     : %zu bytes\n",
       sizeof(packet.payload.voltage));

printf("Current size     : %zu bytes\n",
       sizeof(packet.payload.current));

printf("Error counter    : %zu bytes\n",
       sizeof(packet.payload.error_counter));

printf("Payload fields   : %d bytes\n",
       TELEMETRY_PAYLOAD_SIZE);

    return 0;
}
