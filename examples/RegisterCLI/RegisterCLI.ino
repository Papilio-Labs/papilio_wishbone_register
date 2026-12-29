/**
 * @file RegisterCLI.ino
 * @brief Example demonstrating papilio_wb_register with OS CLI support
 * 
 * This example shows both programmatic API usage and CLI commands.
 * 
 * Programmatic API:
 *   regs.readReg(addr)         - Read register value
 *   regs.writeReg(addr, val)   - Write register value
 * 
 * CLI Commands (type "papilio" to enter CLI mode):
 *   wb_register list           - List all registers
 *   wb_register read <addr>    - Read register
 *   wb_register write <addr> <val> - Write register
 *   wb_register status         - Show device status
 *   wb_register tutorial       - Interactive tutorial
 *   wb_register help           - Show all commands
 */

// The plugin code lives in the library, so it must be enabled for the whole build:
// platformio.ini  ->  build_flags = -DENABLE_PAPILIO_OS
#ifndef ENABLE_PAPILIO_OS
#error "Add -DENABLE_PAPILIO_OS to build_flags in platformio.ini to build this CLI example"
#endif
#include <PapilioOS.h>
#include <PapilioWbRegister.h>

#include <SPI.h>
#include <WishboneSPI.h>

// Papilio RetroCade SPI pins (GPIO 1-4). Never use GPIO 10-13: GPIO12 couples into the reset line on GPIO13.
#define SPI_CLK   1
#define SPI_MOSI  2
#define SPI_CS    3
#define SPI_MISO  4

SPIClass fpgaSPI;

// Register block in slot 0 (base 0x0000), as wired in the papilio_project_template top.v
PapilioWbRegister regs(0x0000);


void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("\n=== Papilio WB Register CLI Example ===\n");
    
    // Initialize Wishbone bus (required for hardware access)
    fpgaSPI.begin(SPI_CLK, SPI_MISO, SPI_MOSI, SPI_CS);
    wishboneInit(&fpgaSPI, SPI_CS);
    
    // Initialize register block
    regs.begin();
    
    // Create the plugin here, not as a global: PapilioOS is a global object in another file, and a
    // plugin built before it exists could register its commands into an object that is then reset.
    static PapilioWbRegisterOS regsOS(&regs);   // registers the wb_register commands

    // Initialize Papilio OS CLI
    PapilioOS.begin();
    
    // Example programmatic usage:
    Serial.println("Programmatic API Demo:");
    
    // Write some test values
    regs.writeReg(0, 0x42);
    regs.writeReg(1, 0xAB);
    regs.writeReg(2, 0xCD);
    
    // Read them back
    Serial.printf("  Register 0: 0x%02X\n", regs.readReg(0));
    Serial.printf("  Register 1: 0x%02X\n", regs.readReg(1));
    Serial.printf("  Register 2: 0x%02X\n", regs.readReg(2));
    
    Serial.println("\nType 'papilio' to enter CLI mode");
    Serial.println("Then try: wb_register tutorial\n");
}

void loop() {
    // Handle CLI input
    PapilioOS.handle();
    
    // Your application code here...
    // Use PapilioOS.isInCLIMode() to suppress output during CLI
    
    static unsigned long lastPrint = 0;
    if (!PapilioOS.isInCLIMode() && millis() - lastPrint > 5000) {
        // Example: periodically print register values
        // Serial.printf("Reg[0] = 0x%02X\n", regs.readReg(0));
        lastPrint = millis();
    }
}
