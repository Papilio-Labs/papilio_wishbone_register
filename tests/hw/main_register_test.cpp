// Hardware test for papilio_wishbone_register on the Papilio RetroCade.
// FPGA: reference design in papilio_wishbone_bus/tests/hw/fpga (register block in slot 0, base 0x0000).
// SPI pins: GPIO 1 (CLK), 2 (MOSI), 3 (CS), 4 (MISO). Never use GPIO 10-13.
#include <Arduino.h>
#include <SPI.h>
#include <WishboneSPI.h>
#include <PapilioWbRegister.h>

#define SPI_CLK   1
#define SPI_MOSI  2
#define SPI_CS    3
#define SPI_MISO  4

SPIClass fpgaSPI;
PapilioWbRegister regs(0x0000);

static uint32_t gPass = 0, gFail = 0;

static void check(const char* what, uint32_t got, uint32_t want) {
  if (got == want) {
    gPass++;
  } else {
    gFail++;
    Serial.printf("[FAIL] %s: got 0x%02X want 0x%02X\n", what, (unsigned)got, (unsigned)want);
  }
}

static void runOnce() {
  gPass = gFail = 0;
  char name[40];

  // Each register holds its own value
  for (uint8_t i = 0; i < 16; i++) regs.writeReg(i, 0xA0 + i);
  for (uint8_t i = 0; i < 16; i++) {
    snprintf(name, sizeof(name), "reg %u pattern", i);
    check(name, regs.readReg(i), (uint8_t)(0xA0 + i));
  }
  // Walking ones and zeros
  for (uint8_t b = 0; b < 8; b++) {
    regs.writeReg(5, 1u << b);
    snprintf(name, sizeof(name), "walking one bit %u", b);
    check(name, regs.readReg(5), 1u << b);
    regs.writeReg(5, (uint8_t)~(1u << b));
    snprintf(name, sizeof(name), "walking zero bit %u", b);
    check(name, regs.readReg(5), (uint8_t)~(1u << b));
  }
  // Neighbours are not disturbed
  regs.writeReg(7, 0x00);
  regs.writeReg(8, 0xFF);
  check("neighbour low", regs.readReg(7), 0x00);
  check("neighbour high", regs.readReg(8), 0xFF);

  Serial.printf("papilio_wishbone_register hw: passed=%lu failed=%lu\n", (unsigned long)gPass, (unsigned long)gFail);
  Serial.println(gFail == 0 ? "RESULT: PASS" : "RESULT: FAIL");
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n=== papilio_wishbone_register hardware test ===");
  fpgaSPI.begin(SPI_CLK, SPI_MISO, SPI_MOSI, SPI_CS);
  wishboneInit(&fpgaSPI, SPI_CS);
  regs.begin();
  runOnce();
}

void loop() {
  delay(5000);
  runOnce();
}
