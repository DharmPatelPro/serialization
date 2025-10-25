/*
 * serialization.h
 *
 *  Created on: Apr 26, 2025
 *      Author: dharm
 */

#ifndef SRC_SERIALIZATION_H_
#define SRC_SERIALIZATIONa_H_



#include <stdint.h>
#include <string.h>

// Configuration constants
#define HEADER_BYTE 0x01
#define FOOTER_BYTE 0x04



   /**
     * Pack a structure into a byte array with header, checksum, and footer
     * @param data Pointer to the structure to be packed
     * @param packetBuffer Buffer to store the resulting packet
     * @return Size of the packet in bytes, or 0 if error
     */
    template<typename T>
    uint16_t serialize(const T* data, uint8_t* packetBuffer) {
        uint16_t expectedPacketSize = sizeof(T);


        // Add header
        packetBuffer[0] = HEADER_BYTE;

        // Copy data
        memcpy(packetBuffer + 1, data, expectedPacketSize);

        // Calculate checksum (simple sum of all data bytes)
        uint8_t checksum = 0;
        for (uint16_t i = 0; i < expectedPacketSize; i++) {
            checksum += packetBuffer[1 + i];
        }

        // Add checksum and footer
        packetBuffer[1 + expectedPacketSize] = checksum;
        packetBuffer[1 + expectedPacketSize + 1] = FOOTER_BYTE;

        return expectedPacketSize + 3; // Total packet size
    }



    /**
     * Receive and unpack data into a structure in one step
     * @param receivedData Buffer containing received data
     * @param data Pointer to the structure to store the unpacked data
     * @return true if a valid packet was found and unpacked, false otherwise
     */
    template<typename T>
    bool deserialize(const uint8_t* receivedData, T* data) {
        uint16_t expectedPacketSize = sizeof(T) + 3; // struct size + header + checksum + footer

        // Look for header byte
        for (uint16_t i = 0; i < expectedPacketSize; i++) {
            // Check if we have a potential header
            if (receivedData[i] == HEADER_BYTE) {
                // Calculate where the footer should be (accounting for buffer wraparound)
                // We need to find (i + expectedPacketSize - 1) % expectedPacketSize
                uint16_t footerPos = (i + expectedPacketSize - 1) % expectedPacketSize;

                // If we find a footer at the expected position
                if (receivedData[footerPos] == FOOTER_BYTE) {
                    // Calculate checksum
                    uint8_t calculatedChecksum = 0;

                    // Extract the payload and calculate checksum
                    uint8_t tempBuffer[sizeof(T)];
                    for (uint16_t j = 0; j < sizeof(T); j++) {
                        uint16_t srcIdx = (i + 1 + j) % expectedPacketSize; // +1 to skip header
                        tempBuffer[j] = receivedData[srcIdx];
                        calculatedChecksum += receivedData[srcIdx];
                    }

                    // Get the checksum byte from the received data
                    uint16_t checksumPos = (i + expectedPacketSize - 2) % expectedPacketSize;
                    uint8_t receivedChecksum = receivedData[checksumPos];

                    // Verify checksum
                    if (calculatedChecksum == receivedChecksum) {
                        // Copy the payload to the output structure
                        memcpy(data, tempBuffer, sizeof(T));
                        return true;
                    }
                }
            }
        }

        return false; // No valid packet found
    }

#endif /* SRC_SERIALIZATION_H_ */
