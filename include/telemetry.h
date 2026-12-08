
#ifndef TELEMETRY_H
#define TELEMETRY_H

#include <stdint.h>

/*
 * Stores the actual sensor measurements.
 * This is the decoded representation of the payload.
 */
typedef struct
{
    uint16_t temperature;
    uint16_t voltage;
    uint16_t current;
    uint32_t error_counter;

} TelemetryData;

/*
 * Represents a complete decoded telemetry packet.
 */
typedef struct
{
    uint8_t version;
    uint8_t message_type;
    uint16_t payload_length;
    uint32_t sequence_number;
    uint32_t timestamp;
    uint16_t flags;

    TelemetryData payload;

} TelemetryPacket;

#endif
