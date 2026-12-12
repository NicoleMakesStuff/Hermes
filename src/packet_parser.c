
#include "parser.h"
#include "protocol.h"
#include "crc32.h"

/*
 * Read a 16-bit integer in little-endian format.
 */
uint16_t read_u16_le(const uint8_t *buffer, size_t *offset)
{
    uint16_t value = buffer[*offset];

    value |= (uint16_t)buffer[*offset + 1] << 8;

    *offset += 2;

    return value;
}

/*
 * Read a 32-bit integer in little-endian format.
 */
uint32_t read_u32_le(const uint8_t *buffer, size_t *offset)
{
    uint32_t value = buffer[*offset];

    value |= (uint32_t)buffer[*offset + 1] << 8;
    value |= (uint32_t)buffer[*offset + 2] << 16;
    value |= (uint32_t)buffer[*offset + 3] << 24;

    *offset += 4;

    return value;
}


int parse_packet(const uint8_t *buffer, size_t length,TelemetryPacket *packet)
{
    /* Check for invalid pointers */
    if (buffer == NULL || packet == NULL)
    {
        return -1;
    }

    /* Check minimum header size */
    if (length < HEADER_SIZE)
    {
        return -1;
    }

    /* Check magic number */
    if (buffer[0] != MAGIC_1 || buffer[1] != MAGIC_2)
    {
        return -1;
    }

    size_t offset = 2;

    /* Read header fields */
    packet->version = buffer[offset++];
    packet->message_type = buffer[offset++];

    packet->payload_length = read_u16_le(buffer, &offset);

    packet->sequence_number = read_u32_le(buffer, &offset);

    packet->timestamp = read_u32_le(buffer, &offset);

    packet->flags = read_u16_le(buffer, &offset);

    /* Validate protocol version and message type */
    if (packet->version != PROTOCOL_VERSION ||
        packet->message_type != MESSAGE_TYPE_TELEMETRY)
    {
        return -1;
    }

    /* Validate payload length */
    if (packet->payload_length != TELEMETRY_PAYLOAD_SIZE)
    {
        return -1;
    }

    /* Validate total packet size */
    size_t expected_size =
        HEADER_SIZE + packet->payload_length + CRC_SIZE;

    if (length != expected_size)
    {
        return -1;
    }

    /* Calculate CRC over header and payload */
    uint32_t calculated_crc =
        crc32_compute(buffer, length - CRC_SIZE);

    /* Read transmitted CRC */
    size_t crc_offset = length - CRC_SIZE;

    uint32_t received_crc =
        read_u32_le(buffer, &crc_offset);

    /* Compare CRC values */
    if (calculated_crc != received_crc)
    {
        return -1;
    }

    /* Decode telemetry payload */
    offset = HEADER_SIZE;

    packet->payload.temperature =
        read_u16_le(buffer, &offset);

    packet->payload.voltage =
        read_u16_le(buffer, &offset);

    packet->payload.current =
        read_u16_le(buffer, &offset);

    packet->payload.error_counter =
        read_u32_le(buffer, &offset);

    return 0;
}

