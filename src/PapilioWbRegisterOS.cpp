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
    static const PapilioArgSpec addrArg[] = {{"addr", PAPILIO_ARG_INT, true, "Register address 0-15"}};
    static const PapilioArgSpec writeArgs[] = {
        {"addr", PAPILIO_ARG_INT, true, "Register address 0-15"},
        {"value", PAPILIO_ARG_INT, true, "Value 0-255"},
    };
    PapilioOS.registerCommand("wb_register", "help", handleHelp,
                              "Show all available commands", nullptr, 0, true);
    PapilioOS.registerCommand("wb_register", "status", handleStatus,
                              "Show device status and configuration", nullptr, 0, true);
    PapilioOS.registerCommand("wb_register", "list", handleList,
                              "List all registers (0x00-0x0F)", nullptr, 0, true);
    PapilioOS.registerCommand("wb_register", "read", handleRead,
                              "Read register: wb_register read <addr>", addrArg, 1, true);
    PapilioOS.registerCommand("wb_register", "write", handleWrite,
                              "Write register: wb_register write <addr> <value>", writeArgs, 2, false);
    PapilioOS.registerCommand("wb_register", "tutorial", handleTutorial,
                              "Interactive step-by-step tutorial");
    // Interactive tutorial: for people only, never listed or run in machine mode (papilio_os 0.4.0)
    PapilioOS.setHidden("wb_register", "tutorial");
}

void PapilioWbRegisterOS::handleHelp(int argc, char** argv) {
    PapilioOS.out().println("\nPapilio WB Register Commands:");
    PapilioOS.out().println("  wb_register status              - Show device status");
    PapilioOS.out().println("  wb_register list                - List all registers (0x00-0x0F)");
    PapilioOS.out().println("  wb_register read <addr>         - Read register value");
    PapilioOS.out().println("  wb_register write <addr> <val>  - Write value to register");
    PapilioOS.out().println("  wb_register tutorial            - Interactive tutorial");
    PapilioOS.out().println("\nAddress format: decimal (16) or hex (0x10)");
    PapilioOS.out().println("Value format: decimal (255) or hex (0xFF)");
}

void PapilioWbRegisterOS::handleStatus(int argc, char** argv) {
    if (!_instance || !_instance->_dev) {
        PapilioOS.out().println("Error: Device not initialized");
        return;
    }
    
    PapilioOS.out().println("\nWB Register Device Status:");
    PapilioOS.out().println("  Type: Simple 8-bit Wishbone Register Block");
    PapilioOS.out().println("  Registers: 16 (0x00 - 0x0F)");
    PapilioOS.out().println("  Width: 8-bit");
    PapilioOS.out().println("  Status: Ready");
}

void PapilioWbRegisterOS::handleList(int argc, char** argv) {
    if (!_instance || !_instance->_dev) {
        PapilioOS.out().println("Error: Device not initialized");
        return;
    }
    
    PapilioOS.out().println("\nRegister Map:");
    PapilioOS.out().println("Address  | Hex Value | Dec Value");
    PapilioOS.out().println("---------+-----------+----------");
    
    for (uint8_t addr = 0; addr < 16; addr++) {
        uint8_t val = _instance->_dev->readReg(addr);
        PapilioOS.out().printf("0x%02X     | 0x%02X      | %3d\n", addr, val, val);
    }
}

void PapilioWbRegisterOS::handleRead(int argc, char** argv) {
    if (!_instance || !_instance->_dev) {
        PapilioOS.out().println("Error: Device not initialized");
        return;
    }
    
    if (argc < 2) {
        PapilioOS.out().println("Usage: wb_register read <addr>");
        PapilioOS.out().println("  addr: Register address (0x00-0x0F or 0-15)");
        return;
    }
    
    long addr = strtol(argv[1], NULL, 0);
    if (addr < 0 || addr > 15) {
        PapilioOS.out().println("Error: Address must be 0x00-0x0F (0-15)");
        return;
    }
    
    uint8_t val = _instance->_dev->readReg((uint8_t)addr);
    PapilioOS.out().printf("Register 0x%02X = 0x%02X (%d)\n", (uint8_t)addr, val, val);
}

void PapilioWbRegisterOS::handleWrite(int argc, char** argv) {
    if (!_instance || !_instance->_dev) {
        PapilioOS.out().println("Error: Device not initialized");
        return;
    }
    
    if (argc < 3) {
        PapilioOS.out().println("Usage: wb_register write <addr> <value>");
        PapilioOS.out().println("  addr:  Register address (0x00-0x0F or 0-15)");
        PapilioOS.out().println("  value: Value to write (0x00-0xFF or 0-255)");
        return;
    }
    
    long addr = strtol(argv[1], NULL, 0);
    if (addr < 0 || addr > 15) {
        PapilioOS.out().println("Error: Address must be 0x00-0x0F (0-15)");
        return;
    }
    
    long val = strtol(argv[2], NULL, 0);
    if (val < 0 || val > 255) {
        PapilioOS.out().println("Error: Value must be 0x00-0xFF (0-255)");
        return;
    }
    
    _instance->_dev->writeReg((uint8_t)addr, (uint8_t)val);
    PapilioOS.out().printf("Wrote 0x%02X to register 0x%02X\n", (uint8_t)val, (uint8_t)addr);
    
    // Read back and verify
    uint8_t readback = _instance->_dev->readReg((uint8_t)addr);
    if (readback == (uint8_t)val) {
        PapilioOS.out().println("Verified: Write successful");
    } else {
        PapilioOS.out().printf("Warning: Read back 0x%02X (expected 0x%02X)\n", readback, (uint8_t)val);
    }
}

void PapilioWbRegisterOS::handleTutorial(int argc, char** argv) {
    // Non-blocking: Papilio OS runs one step per Enter and keeps loop() going
    static const PapilioTutorialStep steps[] = {
        {"Check device status to see configuration", "wb_register status"},
        {"List all registers and their current values", "wb_register list"},
        {"Read a specific register (address 0)", "wb_register read 0"},
        {"Write a value (0x42) to register 0", "wb_register write 0 0x42"},
        {"Read back the register to verify the write", "wb_register read 0"}
    };
    PapilioOS.startTutorial("Register tutorial", steps, sizeof(steps) / sizeof(steps[0]),
                            "Run 'wb_register help' for the full command list.");
}

#endif // ENABLE_PAPILIO_OS
