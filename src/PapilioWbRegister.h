#ifndef PAPILIO_WB_REGISTER_H
#define PAPILIO_WB_REGISTER_H

#include <Arduino.h>
#include <WishboneSPI.h>

/**
 * @brief Wishbone Register Block controller
 * 
 * Provides read/write access to a simple 16-register Wishbone peripheral.
 * Used for basic testing and as a reference implementation.
 * 
 * This class provides the programmatic API for the library. It is always
 * available and has no dependencies on papilio_os.
 * 
 * When ENABLE_PAPILIO_OS is defined, a CLI interface is also available
 * via the PapilioWbRegisterOS plugin.
 * 
 * Register Map:
 *   0x00-0x0F: 16 general-purpose 8-bit registers (read/write)
 */
class PapilioWbRegister {
public:
    /**
     * @brief Construct a new PapilioWbRegister object
     * 
     * @param baseAddress Wishbone base address for this device (default 0x0000)
     */
    PapilioWbRegister(uint16_t baseAddress = 0x0000);

    /**
     * @brief Initialize the device
     * 
     * @return true if initialization successful
     */
    bool begin();

    /**
     * @brief Read a register value
     * 
     * @param addr Register address (0x00-0x0F)
     * @return uint8_t Register value
     */
    uint8_t readReg(uint8_t addr);

    /**
     * @brief Write a register value
     * 
     * @param addr Register address (0x00-0x0F)
     * @param value Value to write
     */
    void writeReg(uint8_t addr, uint8_t value);

    /**
     * @brief Get the base address of this device
     * 
     * @return uint16_t Base address
     */
    uint16_t getBaseAddress() const { return _baseAddress; }

private:
    uint16_t _baseAddress;
};

// Conditionally include OS plugin
#ifdef ENABLE_PAPILIO_OS
#include "PapilioWbRegisterOS.h"
#endif

#endif // PAPILIO_WB_REGISTER_H
