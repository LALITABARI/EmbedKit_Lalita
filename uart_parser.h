
#ifndef UART_PARSER_H
#define UART_PARSER_H

#include <stdint.h>

/* Protocol constants */
#define SOF             0xAA
#define MAX_PAYLOAD     16
#define DEFAULT_TIMEOUT 50U

/* Parser return codes */
#define FRAME_OK          1
#define FRAME_RECEIVING   0
#define CHECKSUM_ERROR   -1
#define TIMEOUT_ERROR    -2
#define LENGTH_ERROR     -3

/* Parser states */
typedef enum
{
    WAIT_FOR_SOF,
    RECEIVE_CMD,
    RECEIVE_LEN,
    RECEIVE_PAYLOAD,
    RECEIVE_CHECKSUM
} ParserState;

/* Parser data structure */
typedef struct
{
    ParserState state;

    uint8_t cmd;
    uint8_t len;
    uint8_t payload[MAX_PAYLOAD];

    uint8_t checksum;
    uint8_t payload_index;

    uint32_t last_byte_time;
    uint32_t timeout_ms;

} UART_Parser;

/* Function declarations */
void parser_reset(UART_Parser *parser);

void parser_init(UART_Parser *parser, uint32_t timeout);

uint8_t calculate_checksum(uint8_t cmd,
                           uint8_t len,
                           const uint8_t *payload);

int parser_feed_byte(UART_Parser *parser,
                     uint8_t byte,
                     uint32_t timestamp);

#endif
