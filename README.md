
# UART Frame Parser - Embedded C Utility Library

## Project Description

This project implements a UART Frame Parser using Embedded C (C99).

The parser processes incoming UART data byte by byte and identifies valid communication frames using a finite state machine (FSM).

### Features

- Byte-by-byte UART frame parsing
- XOR checksum calculation and validation
- Configurable timeout detection
- Invalid payload length detection
- Parser reset and recovery mechanism
- Support for multiple consecutive frames
- Timeout disable functionality

## UART Frame Format

| Field | Size | Description |
|---|---|---|
| SOF | 1 Byte | Start of Frame (0xAA) |
| CMD | 1 Byte | Command |
| LEN | 1 Byte | Payload length (0-16) |
| PAYLOAD | 0-16 Bytes | Data bytes |
| CHECKSUM | 1 Byte | XOR checksum |

**Start of Frame (SOF):** `0xAA`

**Checksum Calculation:**

Checksum = CMD XOR LEN XOR all PAYLOAD bytes

Example:

CMD = 0x01  
LEN = 0x03  
PAYLOAD = 0x10, 0x20, 0x30

Checksum = 0x01 XOR 0x03 XOR 0x10 XOR 0x20 XOR 0x30 = 0x02

## Parser State Machine

The parser uses the following five states:

1. `WAIT_FOR_SOF` - Waits for the start byte (0xAA).
2. `RECEIVE_CMD` - Receives the command byte.
3. `RECEIVE_LEN` - Receives and validates payload length.
4. `RECEIVE_PAYLOAD` - Receives payload bytes.
5. `RECEIVE_CHECKSUM` - Validates the checksum.

## Return Codes

| Code | Description |
|---|---|
| 1 | FRAME_OK |
| 0 | FRAME_RECEIVING |
| -1 | CHECKSUM_ERROR |
| -2 | TIMEOUT_ERROR |
| -3 | LENGTH_ERROR |

## Project Structure

```text
UART_Parser_Assessment/
|
|-- uart_parser.h
|-- uart_parser.c
|-- main.c
|-- README.md
|-- .gitignore
```

## Requirements

- GCC Compiler
- C99 Standard
- Visual Studio Code (optional)

## Compilation

Compile the project using:

```bash
gcc -Wall -std=c99 main.c uart_parser.c -o uart_parser.exe
```

## Execution

On Windows PowerShell:

```powershell
.\uart_parser.exe
```

## Test Cases

1. Valid UART frame reception.
2. Timeout detection and parser recovery.
3. Reception of two valid frames back-to-back.
4. Timeout disabled functionality and checksum error handling.

## Author

**Lalita Bari**
