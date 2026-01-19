#ifndef PAPILIO_WB_REGISTER_OS_H
#define PAPILIO_WB_REGISTER_OS_H

#ifdef ENABLE_PAPILIO_OS

#include <PapilioOS.h>
#include "PapilioWbRegister.h"

/**
 * @brief OS plugin for PapilioWbRegister library
 * 
 * Provides CLI commands for interacting with Wishbone register blocks.
 * Auto-registers with Papilio OS when ENABLE_PAPILIO_OS is defined.
 * 
 * Commands:
 * - wb_register list           - List all configured registers
 * - wb_register read <addr>    - Read from register
 * - wb_register write <addr> <value> - Write to register
 * - wb_register status         - Show device status
 * - wb_register tutorial       - Interactive tutorial
 * - wb_register help           - Show command help
 */
class PapilioWbRegisterOS {
public:
    /**
     * @brief Construct and auto-register the plugin
     * @param dev Pointer to PapilioWbRegister instance
     */
    PapilioWbRegisterOS(PapilioWbRegister* dev);

    /**
     * @brief Set the device instance
     * @param dev Pointer to PapilioWbRegister instance
     */
    void setDevice(PapilioWbRegister* dev);

private:
    PapilioWbRegister* _dev;
    
    void registerCommands();
    
    // Command handlers
    static void handleHelp(int argc, char** argv);
    static void handleStatus(int argc, char** argv);
    static void handleList(int argc, char** argv);
    static void handleRead(int argc, char** argv);
    static void handleWrite(int argc, char** argv);
    static void handleTutorial(int argc, char** argv);
    
    // Tutorial implementation
    static void runTutorial();
    static bool tutorialStep(int stepNum, const char* description, const char* command);
    
    static PapilioWbRegisterOS* _instance;
};

#endif // ENABLE_PAPILIO_OS

#endif // PAPILIO_WB_REGISTER_OS_H
