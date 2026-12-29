# papilio_wishbone_register

A small Wishbone register block for read/write testing and reference designs, with an Arduino class and optional `papilio_os` commands (`wb_register ...`).

## Install

PlatformIO `lib_deps`:

```
https://github.com/Papilio-Labs/papilio_wishbone_register.git
```

Needs `papilio_wishbone_bus` (SPI-to-Wishbone bridge and `WishboneSPI.h`) and `papilio_spi_slave`. `papilio_os` is optional.

## Files

| Path | What |
|------|------|
| `gateware/wb_register_block.v` | Register block (top module of this library) |
| `gateware/README.md` | Gateware ports, parameters and timing |
| `src/PapilioWbRegister.h/.cpp` | Driver class |
| `src/PapilioWbRegisterOS.h/.cpp` | Optional CLI plugin, compiled only when `ENABLE_PAPILIO_OS` is defined for the build (`-DENABLE_PAPILIO_OS`) |
| `examples/RegisterCLI` | Sketch with API and CLI |
| `tests/sim`, `tests/hw` | Simulation and hardware tests |

## FPGA

```verilog
`SLOT_CONNECT(0, wb_register_block, slot0_regs));          // 16 x 8-bit registers
`SLOT_CONNECT(2, wb_register_block #(.DATA_WIDTH(16)), slot2_regs));
```

`wb_register_block` has no pins, so there is no constraint file to add. Parameters: `ADDR_WIDTH` (default 4, depth = 2^ADDR_WIDTH), `DATA_WIDTH` (8, 16, 24 or 32 stored bits), `RESET_VALUE` (default 0). The bus side is always 32 bits wide, reads are zero-extended and `wb_sel_i` selects the byte lanes written.

### Register map (slot base + offset)

| Offset | Access | Description |
|--------|--------|-------------|
| 0x00 - 0x0F | R/W | General-purpose registers (`DATA_WIDTH` bits each, reset to `RESET_VALUE`) |

Every access is acknowledged one clock after the request.

## ESP32 API

```cpp
#include <WishboneSPI.h>
#include <PapilioWbRegister.h>

SPIClass fpgaSPI;
PapilioWbRegister regs(0x0000);          // base address of the slot

void setup() {
  fpgaSPI.begin(1 /*CLK*/, 4 /*MISO*/, 2 /*MOSI*/, 3 /*CS*/);
  wishboneInit(&fpgaSPI, 3);
  regs.begin();
  regs.writeReg(0, 0x42);
  uint8_t v = regs.readReg(0);
}
```

| Call | Description |
|------|-------------|
| `PapilioWbRegister(baseAddress = 0x0000)` | Byte address of the slot |
| `bool begin()` | Always `true`; the bus is set up with `wishboneInit` |
| `uint8_t readReg(addr)` | Read register 0x00-0x0F |
| `void writeReg(addr, value)` | Write register 0x00-0x0F |
| `uint16_t getBaseAddress()` | Base address |

### SPI pins (Papilio RetroCade)

ESP32 GPIO 1 = SPI CLK (FPGA A9), GPIO 2 = MOSI (L12), GPIO 3 = CS (J11), GPIO 4 = MISO (F10). Do not use GPIO 10-13: GPIO12 couples into the reset line on GPIO13.

## CLI (papilio_os)

```cpp
// platformio.ini: build_flags = -DENABLE_PAPILIO_OS
#include <PapilioOS.h>
#include <PapilioWbRegister.h>

PapilioWbRegister regs(0x0000);

void setup() {
  // ... wishboneInit, regs.begin() ...
  static PapilioWbRegisterOS regsOS(&regs);   // registers the commands; build it here, not as a global
  PapilioOS.begin();
}
void loop()  { PapilioOS.handle(); }
```

Type `papilio` in the serial monitor to enter the CLI, then:

| Command | Description |
|---------|-------------|
| `wb_register status` | Base address and device status |
| `wb_register list` | Show registers 0x00-0x0F |
| `wb_register read <addr>` | Read a register (decimal or `0x` hex) |
| `wb_register write <addr> <value>` | Write a register |
| `wb_register tutorial` | Interactive tutorial |
| `wb_register help` | List commands |

Without `ENABLE_PAPILIO_OS` the plugin is not compiled and there is no dependency on `papilio_os`.

## Tests

* `tests/sim`: `python run_all_sims.py` (Icarus Verilog). Reset values, write/readback of all 16 registers, byte-select gating, reset clears registers.
* `tests/hw`: ESP32 sketch for the reference FPGA design; see its README.

## License

MIT, see `LICENSE`.
