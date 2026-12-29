# papilio_wishbone_register - AI Skill

Machine-consumable summary of the library. The README has the full user documentation.

## Purpose
Simple Wishbone register block for bring-up, integration tests and reference designs: 16 general-purpose 8-bit registers by default.

## Register Map (slot base + offset)
| Offset | Access | Description |
|--------|--------|-------------|
| 0x00-0x0F | R/W | General-purpose registers, `DATA_WIDTH` bits, reset to `RESET_VALUE` |

No control bits. The bus side is 32 bits wide; reads are zero-extended; `wb_sel_i[0]` must be set for an 8-bit write to take effect.

## Gateware
- File: `gateware/wb_register_block.v` (README in `gateware/README.md`)
- Module: `wb_register_block`, parameters `ADDR_WIDTH` (4), `DATA_WIDTH` (8, 16, 24 or 32), `RESET_VALUE` (0)
- Ports: `clk`, `rst`, `wb_adr_i[ADDR_WIDTH-1:0]`, `wb_dat_i[31:0]`, `wb_dat_o[31:0]`, `wb_sel_i[3:0]`, `wb_we_i`, `wb_cyc_i`, `wb_stb_i`, `wb_ack_o`
- Wire with `` `SLOT_CONNECT(n, wb_register_block, instance_name)); `` in the template top.v
- No pins; no constraint file needed

## Firmware (`src/`)
- `PapilioWbRegister(uint16_t baseAddress = 0x0000)`, `bool begin()`, `uint8_t readReg(uint8_t addr)`, `void writeReg(uint8_t addr, uint8_t value)`, `uint16_t getBaseAddress()`
- Needs `wishboneInit(&spi, cs)` from `papilio_wishbone_bus` first. SPI pins on the Papilio RetroCade: GPIO 1 (CLK), 2 (MOSI), 3 (CS), 4 (MISO). Never use GPIO 10-13.
- CLI plugin `PapilioWbRegisterOS` (compiled only with `ENABLE_PAPILIO_OS`): `wb_register status|list|read <addr>|write <addr> <value>|tutorial|help`. Sketch loop calls `PapilioOS.handle()`.
- `papilio_os` is an optional dependency.

## Tests
- `tests/sim`: `python run_all_sims.py` runs the self-checking `tb_wb_register.v` with Icarus Verilog.
- `tests/hw`: ESP32 sketch `main_register_test.cpp`; needs the reference FPGA design in `papilio_wishbone_bus/tests/hw/fpga`.

## Notes for AI Assistants
- Keep the register map in this file, the README and `PapilioWbRegister` in step with the gateware.
- Keep to the Papilio library standards (README, AI_SKILL.md, `src/`, `examples/`, `tests/sim`, `tests/hw`, `library.json`).
