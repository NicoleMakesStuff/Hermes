
#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>

/* Packet identification */
#define MAGIC_1 0xA5
#define MAGIC_2 0x5A

/* Protocol configuration */
#define PROTOCOL_VERSION 1
#define MESSAGE_TYPE_TELEMETRY 1

/* Packet sizes */
#define HEADER_SIZE 16
#define CRC_SIZE 4

/* Payload field sizes */
#define TEMPERATURE_SIZE 2
#define VOLTAGE_SIZE 2
#define CURRENT_SIZE 2
#define ERROR_COUNTER_SIZE 4

#define TELEMETRY_PAYLOAD_SIZE \
    (TEMPERATURE_SIZE + VOLTAGE_SIZE + \
     CURRENT_SIZE + ERROR_COUNTER_SIZE)

#define MAX_PAYLOAD_SIZE 256

#define MAX_PACKET_SIZE \
    (HEADER_SIZE + MAX_PAYLOAD_SIZE + CRC_SIZE)

#endif

