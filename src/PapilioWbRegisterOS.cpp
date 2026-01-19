#include "PapilioWbRegisterOS.h"

#ifdef ENABLE_PAPILIO_OS

#include <stdlib.h>

PapilioWbRegisterOS* PapilioWbRegisterOS::_instance = nullptr;

PapilioWbRegisterOS::PapilioWbRegisterOS(PapilioWbRegister* dev) : _dev(dev) {
    _instance = this;
    registerCommands();
}

void PapilioWbRegisterOS::setDevice(PapilioWbRegister* dev) {
    _dev = dev;
}

void PapilioWbRegisterOS::registerCommands() {
    PapilioOS.registerCommand("wb_register", "help", handleHelp, 
                              "Show all available commands");
    PapilioOS.registerCommand("wb_register", "status", handleStatus, 
                              "Show device status and configuration");
    PapilioOS.registerCommand("wb_register", "list", handleList, 
                              "List all registers (0x00-0x0F)");
    PapilioOS.registerCommand("wb_register", "read", handleRead, 
                              "Read register: wb_register read <addr>");
    PapilioOS.registerCommand("wb_register", "write", handleWrite, 
                              "Write register: wb_register write <addr> <value>");
    PapilioOS.registerCommand("wb_register", "tutorial", handleTutorial, 
                              "Interactive step-by-step tutorial");
}

void PapilioWbRegisterOS::handleHelp(int argc, char** argv) {
    Serial.println("\nPapilio WB Register Commands:");
    Serial.println("  wb_register status              - Show device status");
    Serial.println("  wb_register list                - List all registers (0x00-0x0F)");
    Serial.println("  wb_register read <addr>         - Read register value");
    Serial.println("  wb_register write <addr> <val>  - Write value to register");
    Serial.println("  wb_register tutorial            - Interactive tutorial");
    Serial.println("\nAddress format: decimal (16) or hex (0x10)");
    Serial.println("Value format: decimal (255) or hex (0xFF)");
}

void PapilioWbRegisterOS::handleStatus(int argc, char** argv) {
    if (!_instance || !_instance->_dev) {
        Serial.println("Error: Device not initialized");
        return;
    }
    
    Serial.println("\nWB Register Device Status:");
    Serial.println("  Type: Simple 8-bit Wishbone Register Block");
    Serial.println("  Registers: 16 (0x00 - 0x0F)");
    Serial.println("  Width: 8-bit");
    Serial.println("  Status: Ready");
}

void PapilioWbRegisterOS::handleList(int argc, char** argv) {
    if (!_instance || !_instance->_dev) {
        Serial.println("Error: Device not initialized");
        return;
    }
    
    Serial.println("\nRegister Map:");
    Serial.println("Address  | Hex Value | Dec Value");
    Serial.println("---------+-----------+----------");
    
    for (uint8_t addr = 0; addr < 16; addr++) {
        uint8_t val = _instance->_dev->readReg(addr);
        Serial.printf("0x%02X     | 0x%02X      | %3d\n", addr, val, val);
    }
}

void PapilioWbRegisterOS::handleRead(int argc, char** argv) {
    if (!_instance || !_instance->_dev) {
        Serial.println("Error: Device not initialized");
        return;
    }
    
    if (argc < 2) {
        Serial.println("Usage: wb_register read <addr>");
        Serial.println("  addr: Register address (0x00-0x0F or 0-15)");
        return;
    }
    
    long addr = strtol(argv[1], NULL, 0);
    if (addr < 0 || addr > 15) {
        Serial.println("Error: Address must be 0x00-0x0F (0-15)");
        return;
    }
    
    uint8_t val = _instance->_dev->readReg((uint8_t)addr);
    Serial.printf("Register 0x%02X = 0x%02X (%d)\n", (uint8_t)addr, val, val);
}

void PapilioWbRegisterOS::handleWrite(int argc, char** argv) {
    if (!_instance || !_instance->_dev) {
        Serial.println("Error: Device not initialized");
        return;
    }
    
    if (argc < 3) {
        Serial.println("Usage: wb_register write <addr> <value>");
        Serial.println("  addr:  Register address (0x00-0x0F or 0-15)");
        Serial.println("  value: Value to write (0x00-0xFF or 0-255)");
        return;
    }
    
    long addr = strtol(argv[1], NULL, 0);
    if (addr < 0 || addr > 15) {
        Serial.println("Error: Address must be 0x00-0x0F (0-15)");
        return;
    }
    
    long val = strtol(argv[2], NULL, 0);
    if (val < 0 || val > 255) {
        Serial.println("Error: Value must be 0x00-0xFF (0-255)");
        return;
    }
    
    _instance->_dev->writeReg((uint8_t)addr, (uint8_t)val);
    Serial.printf("Wrote 0x%02X to register 0x%02X\n", (uint8_t)val, (uint8_t)addr);
    
    // Read back and verify
    uint8_t readback = _instance->_dev->readReg((uint8_t)addr);
    if (readback == (uint8_t)val) {
        Serial.println("Verified: Write successful");
    } else {
        Serial.printf("Warning: Read back 0x%02X (expected 0x%02X)\n", readback, (uint8_t)val);
    }
}

void PapilioWbRegisterOS::handleTutorial(int argc, char** argv) {
    runTutorial();
}

void PapilioWbRegisterOS::runTutorial() {
    Serial.println("\n========================================");
    Serial.println("   WB Register Interactive Tutorial");
    Serial.println("========================================\n");
    
    Serial.println("This tutorial will guide you through basic register operations.");
    Serial.println("Type 'exit' at any prompt to quit the tutorial.\n");
    
    delay(1000);
    
    if (!_instance || !_instance->_dev) {
        Serial.println("Note: Device not initialized. Tutorial will show commands anyway.");
        Serial.println("In your sketch, create the device in setup():\n");
        Serial.println("  PapilioWbRegister regs(0x1000);");
        Serial.println("  regs.begin();\n");
        delay(1000);
    }
    
    // Step 1: Check status
    if (!tutorialStep(1, "Check device status to see configuration",
                      "wb_register status")) {
        return;
    }
    
    // Step 2: List all registers
    if (!tutorialStep(2, "List all registers and their current values",
                      "wb_register list")) {
        return;
    }
    
    // Step 3: Read a specific register
    if (!tutorialStep(3, "Read a specific register (address 0)",
                      "wb_register read 0")) {
        return;
    }
    
    // Step 4: Write to a register
    if (!tutorialStep(4, "Write a value (0x42) to register 0",
                      "wb_register write 0 0x42")) {
        return;
    }
    
    // Step 5: Read back to verify
    if (!tutorialStep(5, "Read back the register to verify the write",
                      "wb_register read 0")) {
        return;
    }
    
    Serial.println("\n========================================");
    Serial.println("   Tutorial Complete!");
    Serial.println("========================================\n");
    
    Serial.println("You've learned how to:");
    Serial.println("  - Check device status");
    Serial.println("  - List all registers");
    Serial.println("  - Read and write register values");
    Serial.println("\nFor more info, run: wb_register help");
}

bool PapilioWbRegisterOS::tutorialStep(int stepNum, const char* description, 
                                        const char* command) {
    Serial.printf("\nStep %d: %s\n", stepNum, description);
    Serial.printf("Try the command: %s\n", command);
    Serial.print("\nPress Enter when ready (or type 'exit' to quit): ");
    
    // Wait for user input
    while (!Serial.available()) {
        delay(10);
    }
    
    String input = Serial.readStringUntil('\n');
    input.trim();
    Serial.println();
    
    if (input.equalsIgnoreCase("exit") || input.equalsIgnoreCase("quit")) {
        Serial.println("Tutorial exited.");
        return false;
    }
    
    // Execute the command
    Serial.printf("> %s\n", command);
    
    // Parse and execute
    char cmdCopy[128];
    strncpy(cmdCopy, command, sizeof(cmdCopy) - 1);
    cmdCopy[sizeof(cmdCopy) - 1] = '\0';
    
    char* argv[10];
    int argc = 0;
    char* token = strtok(cmdCopy, " ");
    while (token && argc < 10) {
        argv[argc++] = token;
        token = strtok(nullptr, " ");
    }
    
    // Route to handler (skip module name "wb_register")
    if (argc >= 2) {
        if (strcmp(argv[1], "status") == 0) {
            handleStatus(argc - 1, &argv[1]);
        } else if (strcmp(argv[1], "list") == 0) {
            handleList(argc - 1, &argv[1]);
        } else if (strcmp(argv[1], "read") == 0) {
            handleRead(argc - 1, &argv[1]);
        } else if (strcmp(argv[1], "write") == 0) {
            handleWrite(argc - 1, &argv[1]);
        }
    }
    
    delay(1000);
    return true;
}

#endif // ENABLE_PAPILIO_OS
