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

#define ENABLE_PAPILIO_OS
#include <PapilioOS.h>
#include <PapilioWbRegister.h>

// Create register block at base address 0x1000
PapilioWbRegister regs(0x1000);

// Create OS plugin instance (auto-registers commands)
PapilioWbRegisterOS regsOS(&regs);

void setup() {
    Serial.begin(115200);
    while (!Serial) delay(10);
    
    Serial.println("\n=== Papilio WB Register CLI Example ===\n");
    
    // Initialize Wishbone bus (required for hardware access)
    // wishboneInit(&SPI, CS_PIN);  // Uncomment with your CS pin
    
    // Initialize register block
    regs.begin();
    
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
