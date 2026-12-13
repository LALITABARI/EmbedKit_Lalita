
# UART Frame Parser - Embedded C Utility Library

## Project Description

This project implements a UART Frame Parser using Embedded C.

The parser receives UART data byte by byte and identifies valid communication frames using a state machine.

It supports:
- UART frame parsing
- XOR checksum validation
- Configurable timeout detection
- Invalid payload length detection
- Parser reset and recovery
- Multiple frame handling

## Frame Format

| Field | Size |
|---|---|
| SOF | 1 Byte |
| CMD | 1 Byte |
| LEN | 1 Byte |
| PAYLOAD | 0-16 Bytes |
| CHECKSUM | 1 Byte |

SOF = 0xAA

Checksum = XOR of CMD, LEN and all payload bytes.

## Parser States

1. WAIT_FOR_SOF
2. RECEIVE_CMD
3. RECEIVE_LEN
4. RECEIVE_PAYLOAD
5. RECEIVE_CHECKSUM

## Return Codes

| Code | Description |
|---|---|
| 1 | FRAME_OK |
| 0 | FRAME_RECEIVING |
| -1 | CHECKSUM_ERROR |
| -2 | TIMEOUT_ERROR |
| -3 | LENGTH_ERROR |

## Project Files

- uart_parser.h - Constants, structures, states and function declarations.
- uart_parser.c - UART parser implementation.
- main.c - Test cases and demonstration.

## Requirements

- GCC Compiler
- C99 Standard
- Visual Studio Code (optional)

## Compilation

Run the following command:

gcc -Wall -std=c99 main.c uart_parser.c -o uart_parser.exe

## Execution

On Windows PowerShell:

.\uart_parser.exe

## Test Cases

1. Valid UART frame
2. Timeout detection and recovery
3. Two valid frames back-to-back
4. Timeout disabled

## Author

Lalita Bari
