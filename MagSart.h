#ifndef MAGSART
#define MAGSART

/*
zlib/libpng license

Copyright (c) 2026 Wojciech Pałka

This software is provided 'as-is', without any express or implied warranty.
In no event will the authors be held liable for any damages arising from the
use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:

1. The origin of this software must not be misrepresented; you must not
   claim that you wrote the original software. If you use this software in a
   product, an acknowledgment in the product documentation would be
   appreciated but is not required.

2. Altered source versions must be plainly marked as such, and must not
   be misrepresented as being the original software.

3. This notice may not be removed or altered from any source
   distribution.
   */


// MagSart version 1.0
#define MAGSART_VERSION 0x10

// dependencies
#include <stdlib.h>
#include <stdint.h>
#include <string.h>


// This library uses compiler attributes, which is compiler-dependent.
/*
 * Supported compilers:
 * GCC, Clang, AVR-GCC, ARM GCC,
 * MSVC, IAR, Keil ARM Compiler 5,
 * ARM Compiler 6,
 * Microchip XC8, XC16, XC32
 */
//The code below chooses the right code for the given compiler
#if defined(_MSC_VER)

    #define __magsart_packed_begin   __pragma(pack(push, 1))
    #define __magsart_packed_end     __pragma(pack(pop))
    #define __magsart_packed


#elif defined(__ICCARM__) || \
defined(__IAR_SYSTEMS_ICC__) || \
defined(__CC_ARM)

    #define __magsart_packed_begin
    #define __magsart_packed_end
    #define __magsart_packed         __packed


#elif defined(__GNUC__) || \
defined(__clang__) || \
defined(__XC8) || \
defined(__XC16__) || \
defined(__XC32__)

    #define __magsart_packed_begin
    #define __magsart_packed_end
    #define __magsart_packed         __attribute__((__packed__))


#else

#define __magsart_packed_begin
#define __magsart_packed_end
#define __magsart_packed

#endif


///Enums with values used in the frame's protocol

    // Specifies the data type of the variable, used for decoding the frame.
    // The value is used in the frame.
typedef enum {
    MagSart_DATA_uint8_t = 0x11,
    MagSart_DATA_uint16_t = 0x12,
    MagSart_DATA_uint32_t = 0x14,
    MagSart_DATA_int8_t = 0x21,
    MagSart_DATA_int16_t = 0x22,
    MagSart_DATA_int32_t = 0x24,
    MagSart_DATA_float = 0x44,
} MagSart_DataType;

    // Specifies if the variable is an input or an output to the network.
    // The value is used in the frame.
typedef enum {
    MagSart_DIRECTION_uninitialized = 0,
    MagSart_DIRECTION_Slave_Input = 0xB0,
    MagSart_DIRECTION_Slave_Output = 0xB1,
} MagSart_Direction;

    // Transport Layer.
    // Specifies payload sent during communication.
    // The value is used in the frame.
typedef enum {
    MagSart_TOKEN_Device_Discovery = 0x80,
    MagSart_TOKEN_Node_Enumeration = 0x81,
    MagSart_TOKEN_Node_Identification = 0x82,
    MagSart_TOKEN_Data_Transfer = 0x90,
    MagSart_TOKEN_Send_Broadcast_Value = 0x91,
} MagSart_Token;

/// Enums running internally in the device

    //Defines the current device discovery and connection state.
typedef enum {
    MagSart_DISCOVERY_None = 0,               // Device slot is empty and available for use.
    MagSart_DISCOVERY_To_Discover = 1,        // Device address is reserved, awaiting discovery.
    MagSart_DISCOVERY_Identified = 2,         // Device was discovered and its identity confirmed.
    MagSart_DISCOVERY_Configuring = 3,        // Retrieving device information required for data exchange.
    MagSart_DISCOVERY_Connected = 4,          // Device is fully initialized and ready for data exchange.
    MagSart_DISCOVERY_Lost_Connection = 5,    // Static device connection was lost; awaiting reconnection.
} DiscoveryState;

/// Frame Structures

    // 32-bit container for the variable.
    // Data is transferred with bit representation of Big Endian
typedef struct {
    uint8_t data[4];
} MagSart_FrameNodeData;

    // Node encapsulate data with a network id
typedef struct {
    uint8_t id;
    MagSart_FrameNodeData data;
} MagSart_FrameNode;

    // Payload structure used in 'Slave answer Master_Node_Recognition' stage
typedef struct {
    uint8_t id;
    char name[40];
    uint8_t direction;
    uint8_t dataType;
    MagSart_FrameNodeData defaultValue;
} MagSart_FrameNodeMetaData;


    //__magsart_packed... macros refers to the compiler-dependent code
    // theoretically it shouldn't be necessary while the first variable in the union is uint8_t, which would make all variables inside the struct be uint8_t table, which would remove padding by itself. However, I've decided to use macros to be extra sure for the most common compilers, leaving the unpacked option for the unsupported compilers.

    // Complete Frame Structure
__magsart_packed_begin typedef struct __magsart_packed{
    /// logic layer

    // preamble of 5 bytes: 0x02, 0x03, 0x02, 0x03, 0x02
    uint8_t preamble[5];

    /// network layer

    // Device address
    uint8_t address;
    // Meta-Data of a device, e.g., MagSart version. Refer to the documentation for more information.
    uint8_t metaData[5];

    /// transfer layer

    // defines frame payload
    uint8_t token;

    /// data

    //50 byte payload (data)
    union {
        uint8_t raw[50]; // 50 bytes data buffer
        char name[50]; //Slave answer Master_Slave_Recognition
        uint8_t nodeList[10]; //Slave answer Master_Node_Recognition
        uint8_t nodeData; //Master request Master_Node_Recognition
        MagSart_FrameNodeMetaData nodeMetaData; //Slave answer Master_Node_Recognition
        MagSart_FrameNode node[10]; //Master_Node_Sync/BroadCast - Data transfer between devices
    };

    /// logic layer

    // 16-bit CRC in big endian
    uint8_t CRC[2];
} MagSart_Frame; __magsart_packed_end

    // If the compilation error points here, it means compiler made padding, Its then outside of the scope of supported compilers.
    // If you want to repair it by yourself, make changes to the macros at the start of the library.
#ifdef __cplusplus
static_assert(sizeof(MagSart_Frame) == 64, "Invalid Frame size, Compiler Incompatibility");
#else
_Static_assert(sizeof(MagSart_Frame) == 64, "Invalid Frame size, Compiler Incompatibility");
#endif

/// Slave Device structures

    // Slave device meta-data about the linked variable to the network
typedef struct {
    uint8_t id;
    char name[40];
    MagSart_Direction direction;
    MagSart_DataType dataType;
    void *data;

    //The default value is used by the master device to know the value of the variable before the 1st change by the user.
    //This value is sent during the device recognition stage

    MagSart_FrameNodeData defaultValue;
} MagSart_BodyNode;

    // DO NOT EDIT the variables inside - use dedicated functions. Slave device network socket
typedef struct {
    // Address of the device in the network
    uint8_t address;
    // Device name
    char name[50];
    // Contains meta-data of the linked variables
    MagSart_BodyNode nodes[10];

    // Physical layer function declared by the user or the build in function in MagSart macros
    int (*UsartDataRead)(void);
    // Physical layer function declared by the user or the build in function in MagSart macros
    int (*UsartDataWrite)(uint8_t Byte);

    // Physical layer buffer, holding yet uncompleted receive frame
    uint8_t UsartRxBuffer[64];
    // Physical layer variable counting received bytes in uncompleted frame
    uint8_t ByteIndexRx;

    // Contains data from the last broadcast. By default, its 0.
    int32_t broadcast;
} MagSart_SlaveSocket;


/// Master Device Structures

    // Data Container
typedef union {
    uint8_t u8;
    uint16_t u16;
    uint32_t u32;
    int8_t i8;
    int16_t i16;
    int32_t i32;
    float f;
} MagSart_DataUnion;

    //Container holding data and meta-data of the slave device node
typedef struct {
    uint8_t id;
    char name[40];
    MagSart_Direction direction;
    MagSart_DataType dataType;
    MagSart_DataUnion data;
    MagSart_DataUnion defaultValue;
} MagSart_SpiritNode;

    // Container holding the copy of the slave socket on the master device
typedef struct {
    DiscoveryState state;
    // 0 - dynamic
    // 1 - static
    int isStaticallyConnected;
    uint8_t address;
    char name[50];
    MagSart_SpiritNode nodes[10];

    int nodeCount;
    int nodeIt;
} MagSart_Device;


    // Master device network socket
typedef struct {

    /// Public to the user

    // Timeout in milliseconds before connection is considered lost.
    uint32_t responseTimeoutMs;
    // Variable controlling the HotPlug functionality
    // 0 - OFF
    // 1 - ON
    int hotPlug;
    // Read-only, Maximum number of slave devices that the socket can handle. Value defined when calling MagSart_CreateMasterSocket() function.
    int maxNumberOfDevices;
    // Pointer to a structure containing all the data of the connected devices to the network
    MagSart_Device *devices;

    // Stores additional information associated with the last event reported by the function.
    int lastEventData;

    /// Private to the user

    //Physical layer functions

    // DO NOT TOUCH. Physical layer function declared by the user or the build in function in MagSart macros
    int (*UsartDataRead)(void);
    // DO NOT TOUCH. Physical layer function declared by the user or the build in function in MagSart macros
    int (*UsartDataWrite)(uint8_t Byte);
    // DO NOT TOUCH. Physical layer function declared by the user or the build in function in MagSart macros
    uint32_t (*Timems)(void);

    // physical layer containers and variables

    // DO NOT TOUCH. Physical layer buffer, holding yet uncompleted receive frame
    uint8_t UsartRxBuffer[64];
    // DO NOT TOUCH. Physical layer variable counting received bytes in uncompleted frame
    uint8_t ByteIndexRx;
    // DO NOT TOUCH. Transmission guard lock
    int PendingTransmission;
    // DO NOT TOUCH. Transmission guard lock timer
    uint32_t timeRequestms;

    // logic layer variables

    // DO NOT TOUCH. Variable used to check for network integrity errors
    int pendingTransmissionAddress;

    // Hot plug functionality

    // DO NOT TOUCH. Slave address iterator for the discovery loop.
    uint8_t currentDiscoveryAddress;

    // Variables for MasterUpdate() function

    //  DO NOT TOUCH. Variable that holds the table id of the device with which data is currently being exchanged.
    int currentDeviceIt;

    // Broadcast functionality

    //  DO NOT TOUCH. Use MagSart_SendBroadCast. Value indicates if there are data to send over broadcast frame.
    int broadcastToSend;

    //  DO NOT TOUCH. Use MagSart_SendBroadCast. Value to send over the broadcast frame
    int32_t broadcastData;

} MagSart_MasterSocket;

    /// Status codes

    // General information about the code can be checked with the bit 'and' operand ('&'). Functions will prioritize returning more specific information from the group.
    // General Status: (variable & MagSart_Code_Status)
    // General Error: (variable & MagSart_Code_Error)
    // General Frame Receive: (variable & MagSart_Code_Received_Frame)
    // General Recognition State: (variable & MagSart_Code_Recognition_State)
    // Refer to the documentation for more information.
    typedef enum {
        MagSart_Code_Success=0x0, // General success
        // Status
        MagSart_Code_Status=0x10, // General Status code. Use it with '&' operand, as no function returns the value in this form.
        MagSart_Code_Idle=0x11, // No communication was done in this loop.
        MagSart_Code_Observed_Frame=0x12, // Communication to the device of a different address was observed
        MagSart_Code_New_Device_Undiscovered=0x13, // Undiscovered in this loop. Discovering a new device can take several loops.
        MagSart_Code_Device_Disconnected=0x14, // HotPlug device was disconnected. NOTE: Static device returns MagSart_Code_Device_Lost_Connection upon disconnecting without calling a disconnect function. Refer to the documentation for more information.
        MagSart_Code_Device_Reconnected=0x15, // Statically connected device that was lost has reconnected.
        MagSart_Code_Device_Connected=0x16, // Relevant for both HotPug and Static Devices. The device successfully ended the recognition phase, and It's ready to transfer data.
        MagSart_Code_Frame_Send=0x17, // Device has sent the frame. Note: A slave device sends the answer in the same loop as the frame was received, returning only the received frame codes.
        MagSart_Code_BroadCast_Send=0x18, // Master device has sent broadcast frame in this loop.
        // Errors
        MagSart_Code_Error = 0x20, // General Error code. Use it with '&' operand, as no function returns the value in this form.
        MagSart_Code_Socket_Error = 0x21, // Socket pointer = NULL.
        MagSart_Code_Preamble_Error = 0x22, // Frame Preamble is corrupted. Most probable cause are: EMF interference, too long cable for desired bus speed, two devices talking at the same time. Refer to the documentation for more information.
        MagSart_Code_CRC_Error = 0x23, // Frame is corrupted. Most probable cause are: EMF interference, too long cable for desired bus speed, two devices talking at the same time.
        MagSart_Code_Unknown_Node=0x24, // The device communicated with unrecognized variable's id. Refer to the documentation for more information.
        MagSart_Code_Unknown_Token=0x25, // Communication requested unknown payload. Refer to the documentation for more information.
        MagSart_Code_Device_Lost_Connection=0x26, // Statically connected device was disconnected. NOTE: HotPlug Device returns MagSart_Code_Device_Disconnected. Refer to the documentation for more information.
        MagSart_Code_Network_Integrity_Error=0x27, // Answer frame was sent from an unpredicted device. Refer to the documentation for more information.
        MagSart_Code_Communication_Integrity_Error=0x28, // The Received frame contains data that does not correspond to the request.
        MagSart_Code_Device_Space_Is_Full=0x29, // MagSart could not find the space for the new device. Space is specified and allocated during socket creation.
        MagSart_Code_Node_Space_Is_Full=0x2a, // Socket space is full. To add another node, switch to the multisocket implementation. Refer to the documentation for more info.
        MagSart_Code_Internal_Engine_Error=0x2B, // Something terrible happened. The most probable cause was outside modification of the MagSart memory space.
        MagSart_Code_Overlapping_Broadcasts=0x2C, // Request to send broadcast frame overlapped on yet unsent previous broadcast.
        MagSart_Code_Node_Id_Was_Already_Used=0x2D, // Request to link a variable would make duplicated node id on the device.
        // Received Correct Frame
        MagSart_Code_Received_Frame=0x40, // General Frame Received code.
        MagSart_Code_Data_Transfer=0x41, // Data transfer with the current device was successful.
        MagSart_Code_BroadCast_Received=0x42, // Slave device received data via broadcast frame.
        // Recognition state codes
        MagSart_Code_Recognition_State=0x80, // General Recognition State code. Use it with '&' operand, as no function returns the value in this form.
        MagSart_Code_I_Slave_Recognition=0xC4, // First stage of the device recognition. Master device should receive the name of the Slave device.
        MagSart_Code_II_Node_List_Recognition=0xC8, // Second stage of the device recognition. Master device should receive the list of variables of a Slave device.
        MagSart_Code_III_Node_Recognition=0xCC, // Third stage of the device recognition. Master device should receive the meta-data of one variable of a Slave device.

    }MagSart_Codes;

///Constructors

    // MagSart internal helper function.
static inline MagSart_SlaveSocket *MagSart_CreateSlaveSocketRaw(
    uint8_t address,
    const char *name,
    int (*UsartDataRead)(void),
    int (*UsartDataWrite)(uint8_t Byte)
) {
    if (name == NULL) return NULL;
    if (UsartDataRead == NULL || UsartDataWrite == NULL) return NULL;
    if (address == 0) return NULL;

    MagSart_SlaveSocket *ss = (MagSart_SlaveSocket *) malloc(sizeof(MagSart_SlaveSocket));
    if (ss == NULL) return NULL;
    memset(ss, 0, sizeof(MagSart_SlaveSocket));

    strncpy(ss->name, name, sizeof(ss->name) - 1);
    ss->name[sizeof(ss->name) - 1] = '\0';

    ss->UsartDataRead = UsartDataRead;
    ss->UsartDataWrite = UsartDataWrite;
    ss->address = address;

    return ss;
}

    // MagSart internal helper function.
static inline MagSart_MasterSocket *MagSart_CreateMasterSocketRaw(
    int (*UsartDataRead)(void),
    int (*UsartDataWrite)(uint8_t Byte),
    uint32_t (*Timems)(void),
    const int maxNumberOfDevices
) {
    if (UsartDataRead == NULL || UsartDataWrite == NULL || Timems == NULL) return NULL;
    if (maxNumberOfDevices == 0) return NULL;

    MagSart_MasterSocket *ms = (MagSart_MasterSocket *) malloc(sizeof(MagSart_MasterSocket));
    if (ms == NULL) return NULL;
    memset(ms, 0, sizeof(MagSart_MasterSocket));

    ms->UsartDataRead = UsartDataRead;
    ms->UsartDataWrite = UsartDataWrite;
    ms->Timems = Timems;

    ms->maxNumberOfDevices = maxNumberOfDevices;
    ms->hotPlug = 1;
    ms->currentDeviceIt = 0;
    ms->responseTimeoutMs = 20;

    ms->devices = (MagSart_Device *) malloc(sizeof(MagSart_Device) * maxNumberOfDevices);
    if (ms->devices == NULL) {
        free(ms);
        return NULL;
    }
    memset(ms->devices, 0, sizeof(MagSart_Device) * maxNumberOfDevices);


    return ms;
}

    /// Internal Helper Functions

    // MagSart internal helper function.
static inline int MagSart_DataConverter(MagSart_DataType DataType, void *source, void *destination) {
    switch (DataType) {
        case MagSart_DATA_uint8_t: {
            *(uint8_t *) destination = *(uint8_t *) source;
        }
            return 0;
        case MagSart_DATA_uint16_t: {
            *(uint16_t *) destination = *(uint16_t *) source;
        }
            return 0;
        case MagSart_DATA_uint32_t: {
            *(uint32_t *) destination = *(uint32_t *) source;
        }
            return 0;
        case MagSart_DATA_int8_t: {
            *(int8_t *) destination = *(int8_t *) source;
        }
            return 0;
        case MagSart_DATA_int16_t: {
            *(int16_t *) destination = *(int16_t *) source;
        }
            return 0;
        case MagSart_DATA_int32_t: {
            *(int32_t *) destination = *(int32_t *) source;
        }
            return 0;
        case MagSart_DATA_float: {
            *(float *) destination = *(float *) source;
        }
            return 0;
        default: return -1;
    }
}

    // MagSart internal helper function.
static uint16_t MagSart_CRC16(const uint8_t *data, const uint8_t len) {
    uint16_t crc = 0xFFFF;
    for (uint8_t i = 0; i < len; i++) {
        crc ^= (uint16_t) data[i];
        for (uint8_t b = 0; b < 8; b++) {
            if (crc & 1) crc = (crc >> 1) ^ 0xA001;
            else crc >>= 1;
        }
    }
    return crc;
}

    // MagSart internal helper function.
    static inline MagSart_Codes MagSart_CheckCRC(const MagSart_Frame *frame) {

    const uint8_t *FrameBytes = (const uint8_t *) frame;

    const uint16_t CalculatedCRC = MagSart_CRC16(FrameBytes, 62);
    const uint16_t FrameCRC = ((uint16_t) frame->CRC[0] << 8) | (uint16_t) frame->CRC[1];
    if (CalculatedCRC != FrameCRC) {
        return MagSart_Code_CRC_Error;
    }

    return MagSart_Code_Success;
}

    // MagSart internal helper function.
static inline MagSart_Codes MagSart_ReceiveFrame(int (*UsartDataRead)(void), uint8_t *UsartRxBuffer, uint8_t *UsartByteIndex) {

    // variable for preamble error check
    int WasByteReceived = 0;

    while (*UsartByteIndex < 64) {
        const int rawByte = UsartDataRead();
        if (rawByte < 0) break; // no data in usart
        WasByteReceived = 1;

        UsartRxBuffer[*UsartByteIndex] = (uint8_t) rawByte;
        (*UsartByteIndex)++;

        //synchronization 5 byte preamble
        if (*UsartByteIndex == 1 && UsartRxBuffer[0] != 0x02) *UsartByteIndex = 0;
        if (*UsartByteIndex == 2 && UsartRxBuffer[1] != 0x03) *UsartByteIndex = 0;
        if (*UsartByteIndex == 3 && UsartRxBuffer[2] != 0x02) *UsartByteIndex = 0;
        if (*UsartByteIndex == 4 && UsartRxBuffer[3] != 0x03) *UsartByteIndex = 0;
        if (*UsartByteIndex == 5 && UsartRxBuffer[4] != 0x02) *UsartByteIndex = 0;
    }

    if (WasByteReceived==1 && *UsartByteIndex == 0) return MagSart_Code_Preamble_Error;

    //dont parse without a full frame
    if (*UsartByteIndex < 64) {
        return MagSart_Code_Idle;
    }

    // Resets counter for the next iteration
    *UsartByteIndex = 0;
    // Marks a buffer as full to be parsed
    return MagSart_Code_Received_Frame;
}

    // MagSart internal helper function.
    static inline MagSart_Codes MagSart_GetFrameRaw(int (*UsartDataRead)(void), MagSart_Frame* FrameBuffer) {

    static int UsartByteIndex;

    // variable for preamble error check
    int WasByteReceived = 0;

    while (UsartByteIndex < 64) {
        const int rawByte = UsartDataRead();
        if (rawByte < 0) break; // no data in usart
        WasByteReceived = 1;

        uint8_t *UsartRxBuffer = (uint8_t *) FrameBuffer;

        UsartRxBuffer[UsartByteIndex] = (uint8_t) rawByte;
        (UsartByteIndex)++;

        //synchronization 5 byte preamble
        if (UsartByteIndex == 1 && UsartRxBuffer[0] != 0x02) UsartByteIndex = 0;
        if (UsartByteIndex == 2 && UsartRxBuffer[1] != 0x03) UsartByteIndex = 0;
        if (UsartByteIndex == 3 && UsartRxBuffer[2] != 0x02) UsartByteIndex = 0;
        if (UsartByteIndex == 4 && UsartRxBuffer[3] != 0x03) UsartByteIndex = 0;
        if (UsartByteIndex == 5 && UsartRxBuffer[4] != 0x02) UsartByteIndex = 0;
    }

    if (WasByteReceived==1 && UsartByteIndex == 0) return MagSart_Code_Preamble_Error;

    //dont parse without a full frame
    if (UsartByteIndex < 64) {
        return MagSart_Code_Idle;
    }

    // Resets counter for the next iteration
    UsartByteIndex = 0;
    // Marks a buffer as full to be parsed
    return MagSart_Code_Received_Frame;
}

    // MagSart internal helper function.
static inline MagSart_Codes MagSart_SendFrame(int (*UsartDataWrite)(uint8_t Byte), MagSart_Frame *frame) {
    frame->preamble[0] = 0x02;
    frame->preamble[1] = 0x03;
    frame->preamble[2] = 0x02;
    frame->preamble[3] = 0x03;
    frame->preamble[4] = 0x02;

    const uint8_t *FrameBytes = (const uint8_t *) frame;

    const uint16_t crc = MagSart_CRC16(FrameBytes, 62);
    frame->CRC[0] = (uint8_t) ((crc >> 8) & 0xFF); //CRC MSB
    frame->CRC[1] = (uint8_t) (crc & 0xFF); //CRC LSB

    for (int i = 0; i < 64; i++) {
        UsartDataWrite(FrameBytes[i]);
    }

    return MagSart_Code_Success;
}



///Update functions

// Function that runs operations on Slave socket. Requires the received frame via MagSart_GetFrame();
static inline MagSart_Codes MagSart_SlaveMultiUpdate(MagSart_SlaveSocket *socket, MagSart_Frame *ReceivedFrame);

// Function that runs operations on Slave socket. It automatically downloads the data from the network. Use it in the main loop.
static inline MagSart_Codes MagSart_SlaveUpdate(MagSart_SlaveSocket *socket) {

//check for frame
const MagSart_Codes ReceiverState = MagSart_ReceiveFrame(socket->UsartDataRead, socket->UsartRxBuffer, &socket->ByteIndexRx);
    if (ReceiverState != MagSart_Code_Received_Frame) return ReceiverState;
    
    return MagSart_SlaveMultiUpdate(socket, (MagSart_Frame *) socket->UsartRxBuffer);
}

static inline MagSart_Codes MagSart_SlaveMultiUpdate(MagSart_SlaveSocket *socket, MagSart_Frame *ReceivedFrame) {
    if (socket == NULL) return MagSart_Code_Socket_Error;

    // logic layer
    if (MagSart_CheckCRC(ReceivedFrame)==MagSart_Code_CRC_Error) return MagSart_Code_CRC_Error;
    
    // network layer

    // broadcast
    if (ReceivedFrame->address == 0) {

        if (ReceivedFrame->token==MagSart_TOKEN_Send_Broadcast_Value) {
            MagSart_DataConverter(MagSart_DATA_int32_t, &ReceivedFrame->node[0].data, &socket->broadcast);
            return MagSart_Code_BroadCast_Received;
        }
    }

    // regular communication
    if (ReceivedFrame->address != socket->address) return MagSart_Code_Observed_Frame;

    MagSart_Frame FrameToSend = (MagSart_Frame){0};
    FrameToSend.address = socket->address;

    // transport layer
    switch (ReceivedFrame->token) {
        case MagSart_TOKEN_Device_Discovery: {
            FrameToSend.token = MagSart_TOKEN_Device_Discovery;

            strncpy(FrameToSend.name, socket->name, sizeof(FrameToSend.name) - 1);
            FrameToSend.name[sizeof(FrameToSend.name) - 1] = '\0';

            //MagSart version
            FrameToSend.metaData[0]=MAGSART_VERSION;

            MagSart_SendFrame(socket->UsartDataWrite, &FrameToSend);

            return MagSart_Code_I_Slave_Recognition;
        }

        case MagSart_TOKEN_Node_Enumeration: {
            FrameToSend.token = MagSart_TOKEN_Node_Enumeration;

            int it = 0;
            for (int i = 0; i < 10; i++) {
                if (socket->nodes[i].id != 0) {
                    FrameToSend.nodeList[it++] = socket->nodes[i].id;
                    if (it >= (int) sizeof(FrameToSend.nodeList)) break;
                }
            }

            MagSart_SendFrame(socket->UsartDataWrite, &FrameToSend);

            return MagSart_Code_II_Node_List_Recognition;
        }

        case MagSart_TOKEN_Node_Identification: {
            FrameToSend.token = MagSart_TOKEN_Node_Identification;

            for (int i = 0; i < 10; i++) {
                if (socket->nodes[i].id == ReceivedFrame->nodeData) {
                    FrameToSend.nodeMetaData.id = socket->nodes[i].id;
                    FrameToSend.nodeMetaData.dataType = socket->nodes[i].dataType;
                    FrameToSend.nodeMetaData.direction = socket->nodes[i].direction;

                    memcpy(&FrameToSend.nodeMetaData.defaultValue,
                           &socket->nodes[i].defaultValue,
                           sizeof(FrameToSend.nodeMetaData.defaultValue));

                    strncpy(FrameToSend.nodeMetaData.name,
                            socket->nodes[i].name,
                            sizeof(FrameToSend.nodeMetaData.name) - 1);
                    FrameToSend.nodeMetaData.name[sizeof(FrameToSend.nodeMetaData.name) - 1] = '\0';

                    MagSart_SendFrame(socket->UsartDataWrite, &FrameToSend);

                    return MagSart_Code_III_Node_Recognition;
                }
            }

            return MagSart_Code_Unknown_Node;
        }
        break;

        case MagSart_TOKEN_Data_Transfer: {
            // Save data from transfer Master -> Slave
            for (int i = 0; i < 10; i++)
            {
                if (ReceivedFrame->node[i].id == 0) continue;

                for (int j = 0; j < 10; j++) {
                    if (socket->nodes[j].id != ReceivedFrame->node[i].id) continue;
                    if (socket->nodes[j].direction != MagSart_DIRECTION_Slave_Input) continue;

                    MagSart_DataConverter(socket->nodes[j].dataType, &ReceivedFrame->node[i].data,
                                              socket->nodes[j].data);
                }
            }

            // Send data Slave -> Master
            MagSart_Frame DataFrame = (MagSart_Frame){0};
            DataFrame.address = socket->address;
            DataFrame.token = MagSart_TOKEN_Data_Transfer;

            int dataIter = 0;
            for (int i = 0; i < 10; i++) {
                if (socket->nodes[i].id == 0) continue;

                DataFrame.node[dataIter].id = socket->nodes[i].id;
                MagSart_DataConverter(socket->nodes[i].dataType, socket->nodes[i].data,
                                        &DataFrame.node[dataIter].data);
                dataIter++;
            }

            MagSart_SendFrame(socket->UsartDataWrite, &DataFrame);

            return MagSart_Code_Data_Transfer;
        }

        default: {
            return MagSart_Code_Unknown_Token;
        }
    }
}

static inline MagSart_Codes MagSart_MasterUpdate(MagSart_MasterSocket *socket) {
        if (socket == NULL) return MagSart_Code_Socket_Error;

    //Master Rx state
    //check for frame
    const MagSart_Codes ReceiverState = MagSart_ReceiveFrame(socket->UsartDataRead, socket->UsartRxBuffer, &socket->ByteIndexRx);

    // return if no frame was received
    // Idle Code, if happens, is returned later after time check to prevent soft lock
    if (!(ReceiverState == MagSart_Code_Idle || ReceiverState & MagSart_Code_Received_Frame)) {
        socket->lastEventData=0;
        return ReceiverState;
    }


    MagSart_Device *currentDevice = &socket->devices[socket->currentDeviceIt];

    if (ReceiverState == MagSart_Code_Received_Frame) {
        MagSart_Frame *ReceivedFrame = (MagSart_Frame *) socket->UsartRxBuffer;

        if (MagSart_CheckCRC(ReceivedFrame)==MagSart_Code_CRC_Error) {
            socket->lastEventData=0;
            return MagSart_Code_CRC_Error;
        }

        //address check - is the address received the same as for the device it was sent to
        //pendingTransmissionAddress value is 0 if no transmission is occurring
        if (socket->pendingTransmissionAddress) {
            if (socket->pendingTransmissionAddress!=ReceivedFrame->address) {
                socket->lastEventData=ReceivedFrame->address;
                return MagSart_Code_Network_Integrity_Error;
            }
        }


        //guard lock release
        socket->PendingTransmission = 0;

        switch (ReceivedFrame->token) {
            case MagSart_TOKEN_Device_Discovery: {
                // first connection of a device
                if (currentDevice->state == MagSart_DISCOVERY_None || currentDevice->state == MagSart_DISCOVERY_To_Discover) {
                    currentDevice->state = MagSart_DISCOVERY_Identified;
                    currentDevice->address = ReceivedFrame->address;

                    // copy device name from RX frame
                    strncpy(currentDevice->name, ReceivedFrame->name, 49);
                    currentDevice->name[49] = '\0';

                    socket->lastEventData=ReceivedFrame->address;
                    return MagSart_Code_I_Slave_Recognition;
                }
                // Reconnection of a statically connected device.
                // The standard requires to check after the lost of connection - for a statically connected device - if the same device was plugged in. Thus, the first stage of recognition is reapplied.
                else if (currentDevice->state == MagSart_DISCOVERY_Lost_Connection) {
                    if (strncmp(ReceivedFrame->name, currentDevice->name, 50) == 0) {
                        currentDevice->state = MagSart_DISCOVERY_Connected;
                        socket->lastEventData=ReceivedFrame->address;
                        return MagSart_Code_Device_Reconnected;
                    }
                    else {
                        socket->lastEventData=ReceivedFrame->address;
                        return MagSart_Code_Network_Integrity_Error;
                    }
                }

                socket->lastEventData=ReceivedFrame->address;;
                return MagSart_Code_Communication_Integrity_Error;
            }
            case MagSart_TOKEN_Node_Enumeration: {
                if (currentDevice->state == MagSart_DISCOVERY_Identified
                    && currentDevice->address == ReceivedFrame->address) {
                    currentDevice->state = MagSart_DISCOVERY_Configuring;

                    // read the list of nodes' ids
                    uint8_t nodeToRequestList[10];
                    int numNodes = 0;
                    for (int i = 0; i < 10; i++) {
                        uint8_t nid = ReceivedFrame->nodeList[i];
                        if (nid != 0 && numNodes < 10) {
                            nodeToRequestList[numNodes++] = nid;
                        }
                    }
                    // add nodes to the device
                    currentDevice->nodeCount = numNodes;
                    for (int i = 0; i < numNodes; i++) {
                        currentDevice->nodes[i].id = nodeToRequestList[i];
                    }
                    socket->lastEventData=ReceivedFrame->address;
                    return MagSart_Code_II_Node_List_Recognition;
                }
                socket->lastEventData=ReceivedFrame->address;
                return MagSart_Code_Communication_Integrity_Error;
            }
            case MagSart_TOKEN_Node_Identification: {
                if (currentDevice->state == MagSart_DISCOVERY_Configuring) {
                    const MagSart_Frame *CurrentFrame = (MagSart_Frame *) socket->UsartRxBuffer;
                    MagSart_SpiritNode *currentNode = NULL;

                    // Find a node id for which the frame has the information
                    for (int i = 0; i < currentDevice->nodeCount; i++) {
                        if (currentDevice->nodes[i].id == CurrentFrame->nodeMetaData.id) {
                            currentNode = &currentDevice->nodes[i];
                            break;
                        }
                    }
                    // Save information about the node
                    if (currentNode != NULL) {
                        currentNode->dataType = (MagSart_DataType) CurrentFrame->nodeMetaData.dataType;
                        currentNode->direction = (MagSart_Direction) CurrentFrame->nodeMetaData.direction;
                        strncpy(currentNode->name, CurrentFrame->nodeMetaData.name, sizeof(currentNode->name) - 1);
                        currentNode->name[sizeof(currentNode->name) - 1] = '\0';
                        MagSart_DataConverter(  currentNode->dataType,
                                                (void *) &CurrentFrame->nodeMetaData.defaultValue,
                                                &currentNode->data);
                        currentNode->defaultValue = currentNode->data;
                        currentDevice->nodeIt++;
                        // if it was the last node to recognize, then end the recognition phase
                        if (currentDevice->nodeIt == currentDevice->nodeCount) {
                            currentDevice->state = MagSart_DISCOVERY_Connected;
                            socket->lastEventData=ReceivedFrame->address;
                            return MagSart_Code_Device_Connected;
                        }
                    }
                    socket->lastEventData=ReceivedFrame->address;
                    return MagSart_Code_III_Node_Recognition;
                }
                socket->lastEventData=ReceivedFrame->address;
                return MagSart_Code_Communication_Integrity_Error;
            }
            case MagSart_TOKEN_Data_Transfer: {
                if (currentDevice->state == MagSart_DISCOVERY_Connected) {
                    const MagSart_Frame *CurrentFrame = (MagSart_Frame *) socket->UsartRxBuffer;
                    for (int i = 0; i < 10; i++) {
                        for (int j = 0; j < currentDevice->nodeCount; j++) {
                            if (currentDevice->nodes[j].id == CurrentFrame->node[i].id) {
                                if (currentDevice->nodes[j].direction == MagSart_DIRECTION_Slave_Output) {
                                    MagSart_DataConverter(currentDevice->nodes[j].dataType,
                                                              (void *) &CurrentFrame->node[j].data,
                                                              &currentDevice->nodes[j].data);
                                }
                            }
                        }
                    }
                    socket->currentDeviceIt++;
                    socket->lastEventData=ReceivedFrame->address;
                    return MagSart_Code_Data_Transfer;
                }

                socket->lastEventData=ReceivedFrame->address;
                return MagSart_Code_Communication_Integrity_Error;
            }

            default: {
                socket->lastEventData=ReceivedFrame->address;
                return MagSart_Code_Unknown_Token;
            }
        }
    }


    // prevent lock from disconnected device
    const uint32_t now = socket->Timems();
    if (socket->PendingTransmission == 1) {
        if ((uint32_t) (now - socket->timeRequestms) > socket->responseTimeoutMs) {

            // guard lock release
            socket->PendingTransmission = 0;
            socket->pendingTransmissionAddress=0;

            // Cut the loop upon failed discovery on empty spot - The code guarantees the contiguity of connected devices in that table.
            if (socket->devices[socket->currentDeviceIt].state == MagSart_DISCOVERY_None) {
                socket->lastEventData=socket->pendingTransmissionAddress;
                socket->currentDeviceIt = 0;
                return MagSart_Code_New_Device_Undiscovered;
            }

            // device disconnect

            // devices connected via MagSart_ConnectDevice() function are kept - MagSart_Code_Device_Lost_Connection
            if (socket->devices[socket->currentDeviceIt].isStaticallyConnected == true) {

                // mark a spot as to be reconnected
                socket->devices[socket->currentDeviceIt].state = MagSart_DISCOVERY_Lost_Connection;

                // prepare the table iterator for the next loop
                socket->currentDeviceIt++;
                if (socket->currentDeviceIt >= socket->maxNumberOfDevices) {
                    socket->currentDeviceIt = 0;
                }
                socket->lastEventData=socket->pendingTransmissionAddress;
                return MagSart_Code_Device_Lost_Connection;
            }

            // hot plug disconnected devices are marked as DISCOVERY_NONE - MagSart_Code_Device_Disconnected
            else if (socket->devices[socket->currentDeviceIt].isStaticallyConnected == false) {

                // Remove the device keeping the table's contiguity

                // find the last connected device on the list
                int lastDevice = socket->currentDeviceIt;
                for ( lastDevice ; lastDevice < socket->maxNumberOfDevices-1; lastDevice++) {
                    if (socket->devices[lastDevice+1].state == MagSart_DISCOVERY_None)
                        break;
                }

                socket->devices[socket->currentDeviceIt] = socket->devices[lastDevice];
                memset(&socket->devices[lastDevice], 0, sizeof(socket->devices[lastDevice]));

                //this is redundant
                socket->devices[lastDevice].state = MagSart_DISCOVERY_None;

                // table iterator stays the same as new device is now in this place

                socket->lastEventData=socket->pendingTransmissionAddress;
                return MagSart_Code_Device_Disconnected;
            }
        }
    }

    // Master Tx state

    // BroadCast phase
    if (socket->broadcastToSend==1) {
        MagSart_Frame sendFrame={0};

        sendFrame.address=0;
        sendFrame.token=MagSart_TOKEN_Send_Broadcast_Value;
        MagSart_DataConverter(MagSart_DATA_int32_t, &socket->broadcastData, &sendFrame.node[0].data);
        MagSart_SendFrame(socket->UsartDataWrite, &sendFrame);
        socket->broadcastToSend=0;
        return MagSart_Code_BroadCast_Send;
    }


    // return if guard lock is active
    if (socket->PendingTransmission == 1) {
        socket->lastEventData=(now - socket->timeRequestms);
        return MagSart_Code_Idle;
    }

    // prepare the frame to send
    MagSart_Frame FrameToSend = (MagSart_Frame){0};
    currentDevice = &socket->devices[socket->currentDeviceIt];
    switch (currentDevice->state) {

        case MagSart_DISCOVERY_None: {
            if (socket->hotPlug == 0) {
                socket->currentDeviceIt = 0;
                socket->lastEventData=0;
                return MagSart_Code_Idle;
            }

            if (socket->currentDiscoveryAddress == 0) socket->currentDiscoveryAddress++;
            //check if the discovery address is already on the list of the connected devices
            for (int i = 0; i < socket->maxNumberOfDevices; i++) {
                if (socket->devices[i].address == socket->currentDiscoveryAddress) {
                    socket->currentDiscoveryAddress++;
                    socket->lastEventData=0;
                    return MagSart_Code_Idle;
                }
            }

            FrameToSend.address = socket->currentDiscoveryAddress;
            FrameToSend.token = MagSart_TOKEN_Device_Discovery;

            socket->currentDiscoveryAddress++;
        }
        break;

        case MagSart_DISCOVERY_Identified: {
            FrameToSend.address = currentDevice->address;
            FrameToSend.token = MagSart_TOKEN_Node_Enumeration;
        }
        break;

        case MagSart_DISCOVERY_Configuring: {
            FrameToSend.address = currentDevice->address;
            FrameToSend.token = MagSart_TOKEN_Node_Identification;
            FrameToSend.nodeData = currentDevice->nodes[currentDevice->nodeIt].id;
        }
        break;

        case MagSart_DISCOVERY_To_Discover: {
            FrameToSend.address = currentDevice->address;
            FrameToSend.token = MagSart_TOKEN_Device_Discovery;
        }
        break;

        case MagSart_DISCOVERY_Lost_Connection: {
            FrameToSend.address = currentDevice->address;
            FrameToSend.token = MagSart_TOKEN_Device_Discovery;
        }
        break;

        case MagSart_DISCOVERY_Connected: {
            FrameToSend.address = currentDevice->address;
            FrameToSend.token = MagSart_TOKEN_Data_Transfer;

            int nodeIt = 0;
            for (int i = 0; i < currentDevice->nodeCount; i++) {
                if (currentDevice->nodes[i].id == 0) continue;
                if (currentDevice->nodes[i].direction == MagSart_DIRECTION_Slave_Output) continue;

                FrameToSend.node[nodeIt].id = currentDevice->nodes[i].id;
                MagSart_DataConverter(currentDevice->nodes[i].dataType, &currentDevice->nodes[i].data,
                                        &FrameToSend.node[nodeIt].data);
                nodeIt++;
            }
        }
        break;

        default: {
            socket->lastEventData=0;
            return MagSart_Code_Internal_Engine_Error;
        }
    }

    socket->pendingTransmissionAddress=FrameToSend.address;
    MagSart_SendFrame(socket->UsartDataWrite, &FrameToSend);
    socket->PendingTransmission = 1;
    socket->timeRequestms = socket->Timems();

    socket->lastEventData=socket->pendingTransmissionAddress;
    return MagSart_Code_Frame_Send;
}

    /// Nodes

    // Function that links the slave's device node to the network. Allowing it to be sent to the network during SlaveUpdate calls.
inline MagSart_Codes MagSart_LinkVariableRaw(MagSart_SlaveSocket *socket, uint8_t id, void *variable, char *name,
                                MagSart_Direction direction, MagSart_DataType dataType) {

    //check for duplicates
    for (int i=0; i<10; i++) {
        if (socket->nodes[i].id == id) {
            return MagSart_Code_Node_Id_Was_Already_Used;
        }
    }

    for (int i = 0; i < 10; i++) {
        if (socket->nodes[i].id == 0) {
            socket->nodes[i].id = id;
            socket->nodes[i].data = variable;
            socket->nodes[i].direction = direction;
            socket->nodes[i].dataType = dataType;
            memcpy(socket->nodes[i].name, name, sizeof(socket->nodes[i].name) - 1);
            MagSart_DataConverter(dataType, variable, &socket->nodes[i].defaultValue);
            return MagSart_Code_Success;
        }
    }

    return MagSart_Code_Node_Space_Is_Full;
}

#ifdef __cplusplus

static inline MagSart_DataType MagSart_GetDataType(uint8_t v)  { return MagSart_DATA_uint8_t; }
static inline MagSart_DataType MagSart_GetDataType(uint16_t v) { return MagSart_DATA_uint16_t; }
static inline MagSart_DataType MagSart_GetDataType(uint32_t v) { return MagSart_DATA_uint32_t; }
static inline MagSart_DataType MagSart_GetDataType(int8_t v)   { return MagSart_DATA_int8_t; }
static inline MagSart_DataType MagSart_GetDataType(int16_t v)  { return MagSart_DATA_int16_t; }
static inline MagSart_DataType MagSart_GetDataType(int32_t v)  { return MagSart_DATA_int32_t; }
static inline MagSart_DataType MagSart_GetDataType(float v)    { return MagSart_DATA_float; }

// Macro that links the slave's device node to the network with specified name. Allowing it to be sent to the network during SlaveUpdate calls. Works only for the MagSart supported types: uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float.
#define MagSart_LinkVariableWithName(socket, id, variable, name, direction) \
MagSart_LinkVariableRaw((socket), (id), &(variable), (name), (direction), \
MagSart_GetDataType(variable))

// Macro that links the slave's device node to the network. Allowing it to be sent to the network during SlaveUpdate calls. Works only for the MagSart supported types: uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float.
#define MagSart_LinkVariable(socket, id, variable, direction) \
MagSart_LinkVariableWithName(socket, id, variable, #variable, direction)

#else

// Macro that links the slave's device node to the network with specified name. Allowing it to be sent to the network during SlaveUpdate calls. Works only for the MagSart supported types: uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float.
#define MagSart_LinkVariableWithName(socket, id, variable, name, direction) \
MagSart_LinkVariableRaw((socket), (id), &(variable), (name), (direction), \
_Generic((variable), \
    uint8_t:  MagSart_DATA_uint8_t, \
    uint16_t: MagSart_DATA_uint16_t, \
    uint32_t: MagSart_DATA_uint32_t, \
    int8_t:   MagSart_DATA_int8_t, \
    int16_t:  MagSart_DATA_int16_t, \
    int32_t:  MagSart_DATA_int32_t, \
    float:    MagSart_DATA_float \
    ) \
)

// Macro that links the slave's device node to the network. Allowing it to be sent to the network during SlaveUpdate calls. Works only for the MagSart supported types: uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float.
#define MagSart_LinkVariable(socket, id, variable, direction) \
MagSart_LinkVariableWithName(socket, id, variable, #variable, direction)

#endif

    // Marks a device address as static
static inline MagSart_Codes MagSart_ConnectDevice(const MagSart_MasterSocket *socket, const uint8_t address) {
    //check if the address already exists
    for (int i = 0; i < socket->maxNumberOfDevices; i++) {
        if (socket->devices[i].address == address) {
            socket->devices[i].isStaticallyConnected=1;
            return MagSart_Code_Success;
        }
    }

    //add address to the list
    for (int i = 0; i < socket->maxNumberOfDevices; i++) {
        if (socket->devices[i].state == MagSart_DISCOVERY_None) {
            socket->devices[i].address = address;
            socket->devices[i].state = MagSart_DISCOVERY_To_Discover;
            socket->devices[i].isStaticallyConnected=1;
            return MagSart_Code_Success;
        }
    }
    return MagSart_Code_Device_Space_Is_Full;
}
    // Marks a device address as dynamic
static inline MagSart_Codes MagSart_DisconnectDevice(const MagSart_MasterSocket *socket, const uint8_t address) {
    for (int i = 0; i < socket->maxNumberOfDevices; i++) {
        if (socket->devices[i].address == address) {
            socket->devices[i].isStaticallyConnected=0;
            return MagSart_Code_Success;
        }
    }
    return MagSart_Code_Success;
}

    /// Functions / Macros for the input/output to the network
    /// Functions / Macros automatically converts the type of variables


    // MagSart internal helper function
    static inline MagSart_SpiritNode*  MagSart_GetNode(const MagSart_MasterSocket *socket, const uint8_t address, const uint8_t id) {
        for (int i = 0; i < socket->maxNumberOfDevices; i++) {
            if (socket->devices[i].address == address) {
                for (int j = 0; j < socket->devices[i].nodeCount; j++) {
                    if (socket->devices[i].nodes[j].id == id) {
                        return &socket->devices[i].nodes[j];
                    }
                }
            }
        }
        return NULL;
    }

// Get the value from the network to the specified variable.
#define MagSart_GetValue(socket, address, id, variable) \
do { \
    MagSart_SpiritNode *magSart_node = MagSart_GetNode((socket), (address), (id)); \
    if (magSart_node != NULL) { \
        switch (magSart_node->dataType) { \
            case MagSart_DATA_uint8_t:  (variable) = magSart_node->data.u8;  break; \
            case MagSart_DATA_uint16_t: (variable) = magSart_node->data.u16; break; \
            case MagSart_DATA_uint32_t: (variable) = magSart_node->data.u32; break; \
            case MagSart_DATA_int8_t:   (variable) = magSart_node->data.i8;  break; \
            case MagSart_DATA_int16_t:  (variable) = magSart_node->data.i16; break; \
            case MagSart_DATA_int32_t:  (variable) = magSart_node->data.i32; break; \
            case MagSart_DATA_float:    (variable) = magSart_node->data.f;   break; \
            default: break; \
        } \
    } \
} while (0)

// Set the value to the network from the specified variable.
#define MagSart_SetValue(socket, address, id, variable) \
do { \
    MagSart_SpiritNode *magSart_node = MagSart_GetNode((socket), (address), (id)); \
    if (magSart_node != NULL) { \
        switch (magSart_node->dataType) { \
            case MagSart_DATA_uint8_t:  magSart_node->data.u8  = (variable); break; \
            case MagSart_DATA_uint16_t: magSart_node->data.u16 = (variable); break; \
            case MagSart_DATA_uint32_t: magSart_node->data.u32 = (variable); break; \
            case MagSart_DATA_int8_t:   magSart_node->data.i8  = (variable); break; \
            case MagSart_DATA_int16_t:  magSart_node->data.i16 = (variable); break; \
            case MagSart_DATA_int32_t:  magSart_node->data.i32 = (variable); break; \
            case MagSart_DATA_float:    magSart_node->data.f   = (variable); break; \
            default: break; \
        } \
    } \
} while (0)


    /// Network check functions

    // Returns true if connected
    // Returns false if not connected
    // Device is connected when it passes the recognition phase
static inline int MagSart_IsDeviceConnected(const MagSart_MasterSocket *socket, const uint8_t address) {
    for (int i = 0; i < socket->maxNumberOfDevices; i++) {
        if (socket->devices[i].address == address) {
            if (socket->devices[i].state == MagSart_DISCOVERY_Connected) {
                return 1;
            }
        }
    }
    return 0;
}

    // Returns true if exist
    // Returns false if it doesn't exist
static inline int MagSart_DoesTheNodeExist(const MagSart_MasterSocket *socket, const uint8_t address, const uint8_t id) {
    for (int i = 0; i < socket->maxNumberOfDevices; i++) {
        if (socket->devices[i].address == address) {
            for (int j = 0; j < socket->devices[i].nodeCount; j++) {
                if (socket->devices[i].nodes[j].id == id) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

    /// BroadCast Function

    // function that sends a value as a broadcast
static inline MagSart_Codes MagSart_SendBroadCast(MagSart_MasterSocket *socket, int32_t Value) {

    if (socket->broadcastToSend==0) {
        socket->broadcastToSend=1;
        socket->broadcastData=Value;

        return MagSart_Code_Success;
    }
    else {
        return MagSart_Code_Overlapping_Broadcasts;
    }


}

    ///Destructors

inline void MagSart_DestroySlaveSocket(MagSart_SlaveSocket *ss) {
    free(ss);
}

inline void MagSart_DestroyMasterSocket(MagSart_MasterSocket *ms) {
    free(ms->devices);
    free(ms);
}


    /// Implementation built-in functions

    // Windows Implementation. Macros defins physical layer functions. Macro includes windows.h.
#ifdef MagSart_WindowsImplementation

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

    static HANDLE MagSart_Internal_gSerial = NULL;

    // Built-in implementation function to open the usart port. Note: Even that the library provides hot plug functionality, this function requires active com port. This means it needs at least the USB to usart converter plugged in to one of the pc usb ports. The more practical function wasn't developed as it is highly dependent on usage. Refer to the documentation about the built-in implementation functions.
static inline int MagSart_Windows_UsartInit(const char* portName, DWORD baudrate)
    {
        MagSart_Internal_gSerial = CreateFileA(portName,
                              GENERIC_READ | GENERIC_WRITE,
                              0,
                              NULL,
                              OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL,
                              NULL);

        if (MagSart_Internal_gSerial == INVALID_HANDLE_VALUE)
            return -1;

        SetupComm(MagSart_Internal_gSerial, 4096, 4096);
        PurgeComm(MagSart_Internal_gSerial, PURGE_RXCLEAR | PURGE_TXCLEAR);

        DCB dcb = {0};
        dcb.DCBlength = sizeof(dcb);

        if (!GetCommState(MagSart_Internal_gSerial, &dcb))
            return -2;

        dcb.BaudRate = baudrate;
        dcb.ByteSize = 8;
        dcb.Parity   = NOPARITY;
        dcb.StopBits = ONESTOPBIT;

        dcb.fBinary = TRUE;
        dcb.fParity = FALSE;

        dcb.fOutxCtsFlow = FALSE;
        dcb.fOutxDsrFlow = FALSE;
        dcb.fOutX = FALSE;
        dcb.fInX  = FALSE;

        dcb.fDtrControl = DTR_CONTROL_DISABLE;
        dcb.fRtsControl = RTS_CONTROL_DISABLE;

        if (!SetCommState(MagSart_Internal_gSerial, &dcb))
            return -3;

        COMMTIMEOUTS t = {0};
        t.ReadIntervalTimeout         = MAXDWORD;
        t.ReadTotalTimeoutConstant    = 0;
        t.ReadTotalTimeoutMultiplier  = 0;
        t.WriteTotalTimeoutConstant   = 0;
        t.WriteTotalTimeoutMultiplier = 0;

        if (!SetCommTimeouts(MagSart_Internal_gSerial, &t))
            return -4;

        PurgeComm(MagSart_Internal_gSerial, PURGE_RXCLEAR | PURGE_TXCLEAR);

        return 0;
    }

    // Default destructor. Use it at the end of the program.
static inline void MagSart_Windows_UsartClose(void)
    {
        if (MagSart_Internal_gSerial != INVALID_HANDLE_VALUE && MagSart_Internal_gSerial != NULL)
        {
            CloseHandle(MagSart_Internal_gSerial);
            MagSart_Internal_gSerial = INVALID_HANDLE_VALUE;
        }
    }

    // MagSart internal helper function.
static int MagSart_Windows_UsartBufferRead(uint8_t *buffer, DWORD bufferSize)
{
    DWORD bytesRead = 0;

    if (!ReadFile(MagSart_Internal_gSerial,
                  buffer,
                  bufferSize,
                  &bytesRead,
                  NULL))
    {
        return -2;
    }

    return (int)bytesRead;
}

    // Built-in implementation function that returns the first byte of incoming serial data available (or -1 if no data is available). Data type: int
static inline int MagSart_Windows_UsartDataRead(void)
{
    static uint8_t buffer[64];
    static DWORD bufferSize = 0;
    static DWORD bufferIndex = 0;

    // Buffer is empty - try to receive new data from USART
    if (bufferIndex >= bufferSize)
    {
        int result = MagSart_Windows_UsartBufferRead(buffer, sizeof(buffer));

        if (result < 0)
            return result;

        if (result == 0)
            return -1;

        bufferSize = (DWORD)result;
        bufferIndex = 0;
    }

    return (int)buffer[bufferIndex++];
}

    // Built-in implementation function that sends one byte to the network.
    static inline int MagSart_Windows_UsartDataWrite(const uint8_t byte)
{
    static uint8_t buffer[64];
    static DWORD bufferIndex = 0;

    // Add byte to TX buffer
    buffer[bufferIndex++] = byte;

    // Frame is not complete yet
    if (bufferIndex < 64)
        return 0;

    // Send complete frame
    DWORD bytesWritten = 0;

    BOOL result = WriteFile(
        MagSart_Internal_gSerial,
        buffer,
        64,
        &bytesWritten,
        NULL
    );

    // Prepare buffer for next frame
    bufferIndex = 0;

    if (!result)
        return -1;

    if (bytesWritten != 64)
        return -1;

    return 0;
}

    // Built-in implementation function to measure time
static inline uint32_t MagSart_Windows_Timems(void)
    {
        static uint64_t start = 0;

        if (start == 0)
            start = GetTickCount64();

        return (uint32_t)(GetTickCount64() - start);
    }

    // Map the MagSart functions with built-in functions

    // Function creates Slave Socket. Returns NULL on failure. Function uses malloc() inside - Consider it when using outside the setup.
    static inline MagSart_SlaveSocket *MagSart_CreateSlaveSocket(uint8_t address,const char *name) {
        return MagSart_CreateSlaveSocketRaw(address,name,MagSart_Windows_UsartDataRead,MagSart_Windows_UsartDataWrite);
    }

    // Function creates Slave Socket. Returns NULL on failure. Function uses malloc() inside - Consider it when using outside the setup.
    static inline MagSart_MasterSocket *MagSart_CreateMasterSocket(const int maxNumberOfDevices) {
        return MagSart_CreateMasterSocketRaw(MagSart_Windows_UsartDataRead,MagSart_Windows_UsartDataWrite,MagSart_Windows_Timems,maxNumberOfDevices);
    }

    // Function to manually gather the frame. It checks the preamble error.
    // Returns MagSart_Code_Received_Frame if the frame in the buffer is ready to be processed by other functions.
    // Returns MagSart_Code_Idle if the frame is still incomplete.
    static inline int MagSart_GetFrame( MagSart_Frame* FrameBuffer) {
        return MagSart_GetFrameRaw(MagSart_Windows_UsartDataRead,FrameBuffer);
    }

#elif defined(MagSart_ArduinoIDEImplementation)

    int UsartDataReadIDE() { return Serial.read(); }
    int UsartDataWriteIDE(uint8_t Byte) { Serial.write(Byte); return 0; }
    uint32_t Timems() { return millis(); }

    // Function creates Slave Socket. Returns NULL on failure. Function uses malloc() inside - Consider it when using outside the setup.
    static inline MagSart_SlaveSocket *MagSart_CreateSlaveSocket(uint8_t address,const char *name) {
        return MagSart_CreateSlaveSocketRaw(address,name,UsartDataReadIDE,UsartDataWriteIDE);
    }

    // Function creates Slave Socket. Returns NULL on failure. Function uses malloc() inside - Consider it when using outside the setup.
    static inline MagSart_MasterSocket *MagSart_CreateMasterSocket(const int maxNumberOfDevices) {
        return MagSart_CreateMasterSocketRaw(UsartDataReadIDE,UsartDataWriteIDE,Timems,maxNumberOfDevices);
    }

    // Function to manually gather the frame. It checks the preamble error.
    // Returns MagSart_Code_Received_Frame if the frame in the buffer is ready to be processed by other functions.
    // Returns MagSart_Code_Idle if the frame is still incomplete.
    static inline int MagSart_GetFrame( MagSart_Frame* FrameBuffer) {
        return MagSart_GetFrameRaw(UsartDataReadIDE,FrameBuffer);
    }

#else

    // This function requires the user to write implementation-dependent functions. Refer to the documentation for more info.
    // Function creates Slave Socket. Returns NULL on failure. Function uses malloc() inside - Consider it when using outside the setup.
    static inline MagSart_SlaveSocket *MagSart_CreateSlaveSocket(
        uint8_t address,
        const char *name,
        int (*UsartDataRead)(void),
        int (*UsartDataWrite)(uint8_t Byte)
    ) {
         return MagSart_CreateSlaveSocketRaw(address,name,UsartDataRead,UsartDataWrite);
    }

    // This function requires the user to write implementation-dependent functions. Refer to the documentation for more info.
    // Function creates Slave Socket. Returns NULL on failure. Function uses malloc() inside - Consider it when using outside the setup.
    static inline MagSart_MasterSocket *MagSart_CreateMasterSocket(
    int (*UsartDataRead)(void),
    int (*UsartDataWrite)(uint8_t Byte),
    uint32_t (*Timems)(void),
    const int maxNumberOfDevices
) {
        return MagSart_CreateMasterSocketRaw(UsartDataRead,UsartDataWrite,Timems,maxNumberOfDevices);
    }

    // This function requires the user to write implementation-dependent functions. Refer to the documentation for more info.
    // Function to manually gather the frame. It checks the preamble error.
    // Returns MagSart_Code_Received_Frame if the frame in the buffer is ready to be processed by other functions.
    // Returns MagSart_Code_Idle if the frame is still incomplete.
    static inline int MagSart_GetFrame(int (*UsartDataRead)(void), MagSart_Frame* FrameBuffer) {
        return MagSart_GetFrameRaw(UsartDataRead,FrameBuffer);
    }

#endif


#endif //MAGSART
