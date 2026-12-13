
#include <string.h>
#include "uart_parser.h"

/* Reset parser state */
void parser_reset(UART_Parser *parser)
{
    parser->state = WAIT_FOR_SOF;
    parser->payload_index = 0;
    parser->checksum = 0;
}

/* Initialize parser */
void parser_init(UART_Parser *parser, uint32_t timeout)
{
    memset(parser, 0, sizeof(UART_Parser));

    parser->timeout_ms = timeout;
    parser_reset(parser);
}

/* Calculate XOR checksum */
uint8_t calculate_checksum(uint8_t cmd,
                           uint8_t len,
                           const uint8_t *payload)
{
    uint8_t checksum = cmd ^ len;

    for (uint8_t i = 0; i < len; i++)
    {
        checksum ^= payload[i];
    }

    return checksum;
}

/* Process one received byte */
int parser_feed_byte(UART_Parser *parser,
                     uint8_t byte,
                     uint32_t timestamp)
{
    /* Check timeout BEFORE processing current byte */
    if (parser->state != WAIT_FOR_SOF &&
        parser->timeout_ms != 0U)
    {
        uint32_t gap = timestamp - parser->last_byte_time;

        if (gap > parser->timeout_ms)
        {
            parser_reset(parser);
            return TIMEOUT_ERROR;
        }
    }

    /* State machine */
    switch (parser->state)
    {
        case WAIT_FOR_SOF:

            if (byte == SOF)
            {
                parser->state = RECEIVE_CMD;
                parser->last_byte_time = timestamp;
                parser->payload_index = 0;
            }
            break;

        case RECEIVE_CMD:

            parser->cmd = byte;
            parser->checksum = byte;

            parser->state = RECEIVE_LEN;
            parser->last_byte_time = timestamp;
            break;

        case RECEIVE_LEN:

            parser->len = byte;

            if (parser->len > MAX_PAYLOAD)
            {
                parser_reset(parser);
                return LENGTH_ERROR;
            }

            parser->checksum ^= byte;
            parser->payload_index = 0;
            parser->last_byte_time = timestamp;

            if (parser->len == 0U)
            {
                parser->state = RECEIVE_CHECKSUM;
            }
            else
            {
                parser->state = RECEIVE_PAYLOAD;
            }
            break;

        case RECEIVE_PAYLOAD:

            parser->payload[parser->payload_index] = byte;
            parser->checksum ^= byte;
            parser->payload_index++;

            parser->last_byte_time = timestamp;

            if (parser->payload_index >= parser->len)
            {
                parser->state = RECEIVE_CHECKSUM;
            }
            break;

        case RECEIVE_CHECKSUM:

            parser->last_byte_time = timestamp;

            if (byte == parser->checksum)
            {
                parser->state = WAIT_FOR_SOF;
                parser->payload_index = 0;

                return FRAME_OK;
            }
            else
            {
                parser_reset(parser);
                return CHECKSUM_ERROR;
            }

        default:

            parser_reset(parser);
            break;
    }

    return FRAME_RECEIVING;
}
