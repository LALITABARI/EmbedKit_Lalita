
#include <stdio.h>
#include "uart_parser.h"

/* Feed multiple bytes into parser */
void feed_bytes(UART_Parser *parser,
                const uint8_t *bytes,
                const uint32_t *timestamps,
                uint8_t count)
{
    for (uint8_t i = 0; i < count; i++)
    {
        uint8_t byte = bytes[i];
        uint32_t timestamp = timestamps[i];

        int result = parser_feed_byte(parser, byte, timestamp);

        if (result == TIMEOUT_ERROR)
        {
            /* Save timeout gap before processing current byte */
            uint32_t gap = timestamp - parser->last_byte_time;

            printf("t=%3ums byte=0x%02X -> TIMEOUT (%ums gap > %ums) -- parser reset\n",
                   (unsigned int)timestamp,
                   byte,
                   (unsigned int)gap,
                   (unsigned int)parser->timeout_ms);

            /* Re-feed current byte after timeout reset */
            result = parser_feed_byte(parser, byte, timestamp);

            printf("t=%3ums byte=0x%02X -> ",
                   (unsigned int)timestamp,
                   byte);

            if (result == FRAME_OK)
            {
                printf("FRAME OK CMD=0x%02X LEN=%u\n",
                       parser->cmd, parser->len);
            }
            else if (result == CHECKSUM_ERROR)
            {
                printf("CHECKSUM ERROR\n");
            }
            else if (result == LENGTH_ERROR)
            {
                printf("INVALID LENGTH\n");
            }
            else
            {
                printf("receiving... (re-fed after reset)\n");
            }

            continue;
        }

        printf("t=%3ums byte=0x%02X -> ",
               (unsigned int)timestamp,
               byte);

        if (result == FRAME_OK)
        {
            printf("FRAME OK CMD=0x%02X LEN=%u PAYLOAD=[",
                   parser->cmd,
                   parser->len);

            for (uint8_t j = 0; j < parser->len; j++)
            {
                printf("%02X", parser->payload[j]);

                if (j < parser->len - 1)
                {
                    printf(" ");
                }
            }

            printf("]\n");
        }
        else if (result == CHECKSUM_ERROR)
        {
            printf("CHECKSUM ERROR -- parser reset\n");
        }
        else if (result == LENGTH_ERROR)
        {
            printf("INVALID LENGTH -- parser reset\n");
        }
        else
        {
            printf("receiving...\n");
        }
    }
}

/* Main function: Four test cases */
int main(void)
{
    UART_Parser parser;

    /* TEST 1: Clean valid frame */
    printf("\n========== TEST 1: VALID FRAME ==========\n");

    uint8_t test1_bytes[] =
    {
        0xAA, 0x01, 0x03, 0x10,
        0x20, 0x30, 0x02
    };

    uint32_t test1_times[] =
    {
        0, 5, 10, 15, 20, 25, 30
    };

    parser_init(&parser, DEFAULT_TIMEOUT);

    feed_bytes(&parser, test1_bytes, test1_times, 7);


    /* TEST 2: Timeout and recovery */
    printf("\n========== TEST 2: TIMEOUT RECOVERY ==========\n");

    uint8_t test2_bytes[] =
    {
        0xAA, 0x01, 0x03, 0x10,
        0xAA, 0x05, 0x01, 0x7F, 0x7B
    };

    uint32_t test2_times[] =
    {
        0, 5, 10, 15,
        200, 205, 210, 215, 220
    };

    parser_init(&parser, DEFAULT_TIMEOUT);

    feed_bytes(&parser, test2_bytes, test2_times, 9);


    /* TEST 3: Two valid frames back-to-back */
    printf("\n========== TEST 3: TWO VALID FRAMES ==========\n");

    uint8_t test3_bytes[] =
    {
        0xAA, 0x03, 0x01, 0x55, 0x57,
        0xAA, 0x04, 0x02, 0xAA, 0xBB, 0x17
    };

    uint32_t test3_times[] =
    {
        0, 5, 10, 15, 20,
        25, 30, 35, 40, 45, 50
    };

    parser_init(&parser, DEFAULT_TIMEOUT);

    feed_bytes(&parser, test3_bytes, test3_times, 11);


    /* TEST 4: Timeout disabled */
    printf("\n========== TEST 4: TIMEOUT DISABLED ==========\n");

    parser_init(&parser, 0);

    feed_bytes(&parser, test2_bytes, test2_times, 9);

    return 0;
}
