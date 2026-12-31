/*
 This project is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 Multiprotocol is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with Multiprotocol.  If not, see <http://www.gnu.org/licenses/>.
 */

/************************/
/** Firmware Signature **/
/************************/

/*
The firmware signature is appended to the compiled binary image in order to provide information
about the options used to compile the firmware file.  This information is then used by Multi-module 
flashing tools to verify that the image is correct / valid.

In order for the build process to determine the options used to build the firmware this file conditionally
declares 'flag' variables for the options we are interested in.

When the pre-compiler parses the source code these variables are either present or not in the parsed cpp file,
typically '$build_dir$/preproc/ctags_target_for_gcc_minus_e.cpp'.

Once the .bin file is created an additional command-line build tool scans the parsed cpp file, detects the
flags, assembles the signature, and finally appends the signature to the end of the binary file.

The signature is 24 bytes long:
multi-x[8-byte hex code]-[8-byte version number]

For example:
multi-x1234abcd-01020199

The 8-byte hex code is a 32-bit bitmask value indicating the configuration options, currently:

Bit(s)  Bitmask    Option                  Comment
1-2     0x3        Module type             Read as a two-bit value indicating a number from 0-3 which maps to a module type (AVR, STM32, OrangeRX)
3-7     0x7C       Channel order           Read as a five-bit value indicating a number from 0-23 which maps to as channel order (AETR, TAER, RETA, etc) (right-shift two bits to read)
8       0x80       Bootloader support      Indicates whether or not the firmware was built with support for the bootloader
9       0x100      CHECK_FOR_BOOTLOADER    Indicates if CHECK_FOR_BOOTLOADER is defined
10      0x200      INVERT_TELEMETRY        Indicates if INVERT_TELEMETRY is defined
11      0x400      MULTI_STATUS            Indicates if MULTI_STATUS is defined
12      0x800      MULTI_TELEMETRY         Indicates if MULTI_TELEMETRY is defined
13      0x1000     DEBUG_SERIAL            Indicates if DEBUG_SERIAL is defined
14-16   0xE000     Module sub-type         Reads as a three-bit value indicating a number from 0-7 which maps to a module sub-type (right-shift 13 bits to read)

The 8-byte version number is the version number zero-padded to a fixed width of two-bytes per segment and no separator.  
E.g. 1.2.3.45 becomes 01020345.

Multi Telemetery Type can be read from bits 11 and 12 using the bitmask 0xC00 and right-shifting ten bits:
Telemetry Type    Decimal Value   Binary Value
Undefined         0               00
erSkyTX           1               01
OpenTX            2               10

Module types are mapped to the following decimal / binary values:
Module Type       Decimal Value   Binary Valsue
AVR (Atmega328p)  0               00
STM32 (F103)      1               01
OrangeRX (Xmega)  2               10

Module sub-type is currently used for STM32F103 only and is mapped as follows:
Module Type       Sub Type        Decimal Value    Binary Value
STM32 (F103)      STM32F103CB     0                000
STM32 (F103)      STM32F103C8     1                001
STM32 (F103)      T18 5in1        2                010

Channel orders are mapped to the following decimal / binary values:
Channel Order	  Decimal Value	  Binary Value
AETR	          0	              00000
AERT	          1	              00001
ARET	          2	              00010
ARTE	          3	              00011
ATRE	          4	              00100
ATER	          5	              00101
EATR	          6	              00110
EART	          7	              00111
ERAT	          8	              01000
ERTA	          9	              01001
ETRA	          10	          01010
ETAR	          11	          01011
TEAR	          12	          01100
TERA	          13	          01101
TREA	          14	          01110
TRAE	          15	          01111
TARE	          16	          10000
TAER	          17	          10001
RETA	          18	          10010
REAT	          19	          10011
RAET	          20	          10100
RATE	          21	          10101
RTAE	          22	          10110
RTEA	          23	          10111
*/
 
// Set the flags for detecting and writing the firmware signature.
// Each option sets both its firmwareFlag_ variable, which the board package's do_version tool greps
// from the pre-processor output, and its MULTI_SIG_ value for the embedded signature further down.
#if defined (CHECK_FOR_BOOTLOADER)
    bool firmwareFlag_CHECK_FOR_BOOTLOADER = true;
    #define MULTI_SIG_CHECK_FOR_BOOTLOADER 1
#endif
#if defined (INVERT_TELEMETRY)
    bool firmwareFlag_INVERT_TELEMETRY = true;
    #define MULTI_SIG_INVERT_TELEMETRY 1
#endif
#if defined (MULTI_STATUS)
    bool firmwareFlag_MULTI_STATUS = true;
    #define MULTI_SIG_MULTI_STATUS 1
#endif
#if defined (MULTI_TELEMETRY)
    bool firmwareFlag_MULTI_TELEMETRY = true;
    #define MULTI_SIG_MULTI_TELEMETRY 1
#endif
#if defined (DEBUG_SERIAL)
    bool firmwareFlag_DEBUG_SERIAL = true;
    #define MULTI_SIG_DEBUG_SERIAL 1
#endif

// STM32 Module sub-type flags
#if defined (MCU_STM32F103CB)
    bool firmwareFlag_MCU_STM32F103CB = true;
#endif
#if defined (MCU_STM32F103C8)
    bool firmwareFlag_MCU_STM32F103C8 = true;
    #define MULTI_SIG_SUB_TYPE 1
#endif
#if defined (MULTI_5IN1_INTERNAL)
    bool firmwareFlag_MULTI_5IN1_INTERNAL = true;
    #if defined (MCU_STM32F103CB)
        #define MULTI_SIG_SUB_TYPE 2
    #endif
#endif

// Channel order flags
#if defined (AETR)
    bool firmwareFlag_ChannelOrder_AETR = true;
    #define MULTI_SIG_CHANNEL_ORDER 0
#endif
#if defined (AERT)
    bool firmwareFlag_ChannelOrder_AERT = true;
    #define MULTI_SIG_CHANNEL_ORDER 1
#endif
#if defined (ARET)
    bool firmwareFlag_ChannelOrder_ARET = true;
    #define MULTI_SIG_CHANNEL_ORDER 2
#endif
#if defined (ARTE)
    bool firmwareFlag_ChannelOrder_ARTE = true;
    #define MULTI_SIG_CHANNEL_ORDER 3
#endif
#if defined (ATRE)
    bool firmwareFlag_ChannelOrder_ATRE = true;
    #define MULTI_SIG_CHANNEL_ORDER 4
#endif
#if defined (ATER)
    bool firmwareFlag_ChannelOrder_ATER = true;
    #define MULTI_SIG_CHANNEL_ORDER 5
#endif
#if defined (EATR)
    bool firmwareFlag_ChannelOrder_EATR = true;
    #define MULTI_SIG_CHANNEL_ORDER 6
#endif
#if defined (EART)
    bool firmwareFlag_ChannelOrder_EART = true;
    #define MULTI_SIG_CHANNEL_ORDER 7
#endif
#if defined (ERAT)
    bool firmwareFlag_ChannelOrder_ERAT = true;
    #define MULTI_SIG_CHANNEL_ORDER 8
#endif
#if defined (ERTA)
    bool firmwareFlag_ChannelOrder_ERTA = true;
    #define MULTI_SIG_CHANNEL_ORDER 9
#endif
#if defined (ETRA)
    bool firmwareFlag_ChannelOrder_ETRA = true;
    #define MULTI_SIG_CHANNEL_ORDER 10
#endif
#if defined (ETAR)
    bool firmwareFlag_ChannelOrder_ETAR = true;
    #define MULTI_SIG_CHANNEL_ORDER 11
#endif
#if defined (TEAR)
    bool firmwareFlag_ChannelOrder_TEAR = true;
    #define MULTI_SIG_CHANNEL_ORDER 12
#endif
#if defined (TERA)
    bool firmwareFlag_ChannelOrder_TERA = true;
    #define MULTI_SIG_CHANNEL_ORDER 13
#endif
#if defined (TREA)
    bool firmwareFlag_ChannelOrder_TREA = true;
    #define MULTI_SIG_CHANNEL_ORDER 14
#endif
#if defined (TRAE)
    bool firmwareFlag_ChannelOrder_TRAE = true;
    #define MULTI_SIG_CHANNEL_ORDER 15
#endif
#if defined (TARE)
    bool firmwareFlag_ChannelOrder_TARE = true;
    #define MULTI_SIG_CHANNEL_ORDER 16
#endif
#if defined (TAER)
    bool firmwareFlag_ChannelOrder_TAER = true;
    #define MULTI_SIG_CHANNEL_ORDER 17
#endif
#if defined (RETA)
    bool firmwareFlag_ChannelOrder_RETA = true;
    #define MULTI_SIG_CHANNEL_ORDER 18
#endif
#if defined (REAT)
    bool firmwareFlag_ChannelOrder_REAT = true;
    #define MULTI_SIG_CHANNEL_ORDER 19
#endif
#if defined (RAET)
    bool firmwareFlag_ChannelOrder_RAET = true;
    #define MULTI_SIG_CHANNEL_ORDER 20
#endif
#if defined (RATE)
    bool firmwareFlag_ChannelOrder_RATE = true;
    #define MULTI_SIG_CHANNEL_ORDER 21
#endif
#if defined (RTAE)
    bool firmwareFlag_ChannelOrder_RTAE = true;
    #define MULTI_SIG_CHANNEL_ORDER 22
#endif
#if defined (RTEA)
    bool firmwareFlag_ChannelOrder_RTEA = true;
    #define MULTI_SIG_CHANNEL_ORDER 23
#endif

// Module type: AVR 0, STM32 1, OrangeRX 2
#if defined (STM32_BOARD)
    #define MULTI_SIG_MODULE_TYPE 1
#elif defined (ORANGE_TX)
    #define MULTI_SIG_MODULE_TYPE 2
#else
    #define MULTI_SIG_MODULE_TYPE 0
#endif

// Bootloader support comes from the board selected in the IDE (its build.board)
#if defined (ARDUINO_MULTI_STM32_WITH_BOOT) || defined (ARDUINO_MULTI_FLASH_FROM_TX)
    #define MULTI_SIG_BOOTLOADER 1
#else
    #define MULTI_SIG_BOOTLOADER 0
#endif

// Defaults for the options that aren't set: off, sub-type 0 (STM32F103CB), channel order 31 (none)
#ifndef MULTI_SIG_CHECK_FOR_BOOTLOADER
    #define MULTI_SIG_CHECK_FOR_BOOTLOADER 0
#endif
#ifndef MULTI_SIG_INVERT_TELEMETRY
    #define MULTI_SIG_INVERT_TELEMETRY 0
#endif
#ifndef MULTI_SIG_MULTI_STATUS
    #define MULTI_SIG_MULTI_STATUS 0
#endif
#ifndef MULTI_SIG_MULTI_TELEMETRY
    #define MULTI_SIG_MULTI_TELEMETRY 0
#endif
#ifndef MULTI_SIG_DEBUG_SERIAL
    #define MULTI_SIG_DEBUG_SERIAL 0
#endif
#ifndef MULTI_SIG_SUB_TYPE
    #define MULTI_SIG_SUB_TYPE 0
#endif
#ifndef MULTI_SIG_CHANNEL_ORDER
    #define MULTI_SIG_CHANNEL_ORDER 31
#endif

/*
Embedded signature

The same 24-character signature, built by the compiler from the MULTI_SIG_ values above, so a build
tool no longer has to read the pre-processor output (arduino-cli 0.33 and later, including Arduino
IDE 2, don't write 'preproc/ctags_target_for_gcc_minus_e.cpp' any more).

It's kept in its own non-allocated ELF section, ".multi_sig": it takes no flash, isn't part of
the .bin made by objcopy, and --gc-sections leaves it alone. After objcopy, a build tool
(buildroot/bin/multi_sign.py) reads it from the .elf and appends it to the .bin.

The section name carries its own flags ("", no "a"), and the assembler comment character hides
the flags the compiler adds after the name.
*/
#define MULTI_SIG_FLAGS ( (uint32_t)MULTI_SIG_MODULE_TYPE            \
    | ((uint32_t)MULTI_SIG_CHANNEL_ORDER                      << 2)  \
    | ((uint32_t)MULTI_SIG_BOOTLOADER                         << 7)  \
    | ((uint32_t)MULTI_SIG_CHECK_FOR_BOOTLOADER               << 8)  \
    | ((uint32_t)MULTI_SIG_INVERT_TELEMETRY                   << 9)  \
    | ((uint32_t)MULTI_SIG_MULTI_STATUS                       << 10) \
    | ((uint32_t)MULTI_SIG_MULTI_TELEMETRY                    << 11) \
    | ((uint32_t)MULTI_SIG_DEBUG_SERIAL                       << 12) \
    | ((uint32_t)MULTI_SIG_SUB_TYPE                           << 13) )
// One hex digit of the flags, most significant first (n = 7..0)
#define MULTI_SIG_HEX(n) ((char)( ((MULTI_SIG_FLAGS >> (4*(n))) & 0xF) < 10      \
    ? '0' + ((MULTI_SIG_FLAGS >> (4*(n))) & 0xF)                                \
    : 'a' - 10 + ((MULTI_SIG_FLAGS >> (4*(n))) & 0xF) ))
// A version number as 2 decimal digits
#define MULTI_SIG_DEC2(v) (char)('0' + ((v) / 10) % 10), (char)('0' + (v) % 10)

#if defined (__arm__)
    #define MULTI_SIG_SECTION ".multi_sig,\"\",%progbits @"
#else // AVR and XMEGA
    #define MULTI_SIG_SECTION ".multi_sig,\"\",@progbits ;"
#endif

extern const char multi_firmware_signature[24];
const char multi_firmware_signature[24] __attribute__((section(MULTI_SIG_SECTION), used)) = {
    'm','u','l','t','i','-','x',
    MULTI_SIG_HEX(7), MULTI_SIG_HEX(6), MULTI_SIG_HEX(5), MULTI_SIG_HEX(4),
    MULTI_SIG_HEX(3), MULTI_SIG_HEX(2), MULTI_SIG_HEX(1), MULTI_SIG_HEX(0),
    '-',
    MULTI_SIG_DEC2(VERSION_MAJOR), MULTI_SIG_DEC2(VERSION_MINOR),
    MULTI_SIG_DEC2(VERSION_REVISION), MULTI_SIG_DEC2(VERSION_PATCH_LEVEL)
};
