# libdisk v27.1.3 - An x86 LBA functions library
This is a public domain library with 2 LBA functions that make loading a program within a bootloader easier.

## Functions
`libdisk_verifsup`: Verify support for LBA disk access functions
- **Input**: `DL` - disk drive
- **Output**: `CF` - supported (clear) or not supported (set)
- **Clobbers**: `AH`, `BX`, `CX`, `DH`

`libdisk_rwfunc`: Read (or write) using LBA
- **Input**: `DL` - disk drive; `AH` - `0x42`: read, `0x43`: write; `DS:SI` - DAP
- **Output**: `CF` - success (clear) or failure (set)
- **Clobbers**: `AX`
- **Note**: This function always writes without verification.

## Including in your bootloader code
To use this library in your bootloader code, put `%include "<path to libdisk.inc>"` below the main code if using NASM. Make sure that the main code cannot fall through into this library's code.

## Dependencies
There are no dependencies for the library. The library is intended for execution in 16-bit Real Mode with interrupts enabled and Intel syntax.

## Credit
You do not need to credit me if you use this library, since it is public domain.
