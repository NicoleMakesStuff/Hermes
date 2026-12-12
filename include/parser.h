
#ifndef PARSER_H
#define PARSER_H

#include <stdint.h>
#include <stddef.h>

#include "telemetry.h"

/* Read a 16-bit little-endian integer */
uint16_t read_u16_le(const uint8_t *buffer, size_t *offset);

/* Read a 32-bit little-endian integer */
uint32_t read_u32_le(const uint8_t *buffer, size_t *offset);

/* Parse and validate a complete telemetry packet */
int parse_packet(
    const uint8_t *buffer,
    size_t length,
    TelemetryPacket *packet
);

#endif // PARSER_H