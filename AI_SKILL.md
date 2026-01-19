# papilio_wb_register - AI Skill

This file provides machine-consumable details about the `papilio_wb_register` library for AI assistants.

## Purpose
Simple Wishbone register block used for bring-up, integration tests, and examples. Exposes 16 8-bit registers by default.

## Register Map
- Addresses 0x00 - 0x0F: General purpose 8-bit registers.

No special control bits are defined — all registers are full read/write.

## Gateware
- Module: `wb_register_block`
- Parameters: `ADDR_WIDTH` (default 4), `DATA_WIDTH` (default 8), `RESET_VALUE` (default 0)
- Ports: `clk`, `rst`, `wb_adr_i`, `wb_dat_i`, `wb_dat_o`, `wb_we_i`, `wb_cyc_i`, `wb_stb_i`, `wb_ack_o`

## Firmware
Provide a small `PapilioWbRegister` wrapper in `src/` that exposes `begin()`, `readReg(uint8_t)`, and `writeReg(uint8_t, uint8_t)`. It uses the project's `WishboneSPI`/`Wishbone` helpers when available.

## Tests
- Simulation testbench `tests/sim/tb_wb_register.v` demonstrates simple write/read verification.
- Use `papilio_dev_tools` simulation runner where available.

## Constraints
Provide board-specific pin constraint files in `gateware/constraints/`.

## Notes for AI Assistants
- When asked to modify or extend this library, keep changes consistent with Papilio library standards: add `AI_SKILL.md`, `src/` API, `examples/`, `tests/`, and `gateware/constraints/` as needed.
