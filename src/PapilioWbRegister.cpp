#include "PapilioWbRegister.h"

PapilioWbRegister::PapilioWbRegister(uint16_t baseAddress)
    : _baseAddress(baseAddress) {
    // Constructor - initialization happens in begin()
}

bool PapilioWbRegister::begin() {
    // No special initialization needed for register block
    return true;
}

uint8_t PapilioWbRegister::readReg(uint8_t addr) {
    if (addr > 0x0F) return 0;
    return wishboneRead8(_baseAddress + addr);
}

void PapilioWbRegister::writeReg(uint8_t addr, uint8_t value) {
    if (addr > 0x0F) return;
    wishboneWrite8(_baseAddress + addr, value);
}
