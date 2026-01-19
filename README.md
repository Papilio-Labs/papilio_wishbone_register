# papilio_wishbone_register

Simple Wishbone register block (8-bit data) for bridge bring-up and integration tests.

## Module

`wb_register_block.v`
- 8-bit Wishbone, parameterizable depth (default 16 registers).
- Classic single-cycle acknowledge; writes update the addressed register; reads return its contents.
- Synchronous reset clears registers to `RESET_VALUE` (default 0).

### Ports
- `clk`, `rst` — system clock and synchronous reset (active high).
- `wb_adr_i[ADDR_WIDTH-1:0]` — register address.
- `wb_dat_i[7:0]` — write data.
- `wb_dat_o[7:0]` — read data.
- `wb_we_i` — write enable (1=write, 0=read).
- `wb_cyc_i`, `wb_stb_i` — Wishbone cycle/strobe.
- `wb_ack_o` — acknowledge (pulses high for one cycle per access).

### Parameters
- `ADDR_WIDTH` (default 4) → depth = 2^ADDR_WIDTH registers.
- `DATA_WIDTH` (default 8).
- `RESET_VALUE` (default 0) applied to all registers on reset.

## Usage
1) Add the library to your PlatformIO project (libs/papilio_wb_register).
2) Instantiate `wb_register_block` behind your SPI-to-Wishbone bridge:

```verilog
wb_register_block #(
    .ADDR_WIDTH(4), // 16 registers
    .DATA_WIDTH(8)
) regs (
    .clk(clk),
    .rst(rst),
    .wb_adr_i(wb_adr),
    .wb_dat_i(wb_dat_m2s),
    .wb_dat_o(wb_dat_s2m),
    .wb_we_i(wb_we),
    .wb_cyc_i(wb_cyc),
    .wb_stb_i(wb_stb),
    .wb_ack_o(wb_ack)
);
```

3) From the ESP32 side, use `WishboneSPI` to write/read addresses 0x00–0x0F and confirm round-trips.

## Papilio OS CLI Interface (Optional)

This library includes an **optional** interactive CLI for register inspection and manipulation. Enable it by defining `ENABLE_PAPILIO_OS` before including the library.

### Enabling CLI Mode

Add to your `platformio.ini`:

```ini
build_flags = 
    -DENABLE_PAPILIO_OS
```

Or in your sketch:

```cpp
#define ENABLE_PAPILIO_OS
#include <PapilioOS.h>
#include <PapilioWbRegister.h>

void setup() {
    Serial.begin(115200);
    PapilioOS.begin();  // Initialize CLI framework
}

void loop() {
    PapilioOS.handle();  // Process CLI commands
    // Your code here...
}
```

### Available Commands

The `wb_register` module provides these commands:

| Command | Description | Example |
|---------|-------------|---------|
| `wb_register list` | List all configured registers | `wb_register list` |
| `wb_register read <addr>` | Read from register address | `wb_register read 0x10` |
| `wb_register write <addr> <value>` | Write to register address | `wb_register write 0x10 0xAB` |
| `wb_register tutorial` | Interactive step-by-step guide | `wb_register tutorial` |
| `wb_register help` | Show command help | `wb_register help` |

### CLI Usage Examples

**Entering CLI Mode:**

```
Type "papilio" or press ESC to enter CLI...

[papilio] 
```

**Listing Registers:**

```
[papilio] wb_register list

Configured Registers:
┌─────────┬────────────┬───────┐
│ Address │    Name    │ Value │
├─────────┼────────────┼───────┤
│  0x1000 │ STATUS_REG │  0x00 │
│  0x1001 │ CTRL_REG   │  0x00 │
│  0x1002 │ DATA_REG   │  0x00 │
└─────────┴────────────┴───────┘
```

**Reading a Register:**

```
[papilio] wb_register read 0x1000
Read from address 0x1000: 0x42
```

**Writing to a Register:**

```
[papilio] wb_register write 0x1000 0xFF
Wrote 0xFF to address 0x1000
Verification: 0xFF
```

**Interactive Tutorial:**

```
[papilio] wb_register tutorial

╔══════════════════════════════════════╗
║  Wishbone Register Tutorial          ║
╚══════════════════════════════════════╝

This tutorial will guide you through:
  1. Listing all registers
  2. Reading a register
  3. Writing to a register

Step 1: List Registers
----------------------
Try the command: wb_register list

Your turn> wb_register list
[Register list displayed...]

Step 2: Read a Register
-----------------------
Try: wb_register read 0x1000

Your turn> ...
```

### Command Details

#### Address Formats

Addresses can be specified in:
- **Hexadecimal** with `0x` prefix: `0x1000`, `0xAB`
- **Decimal**: `4096`, `171`

#### Tutorial Mode

The tutorial provides an interactive, step-by-step introduction:
- Validates your commands at each step
- Provides hints if commands are incorrect
- Allows early exit by typing `exit` or `quit`
- Works even when no registers are configured (explains the situation)

### Programming Examples

**Programmatic Access (always available):**

```cpp
#include <PapilioWbRegister.h>

PapilioWbRegister reg;

void setup() {
    // Configure register at address 0x1000
    reg.configure(0x1000, "STATUS_REG");
    
    // Read/write programmatically
    uint8_t value = reg.read(0x1000);
    reg.write(0x1000, 0x42);
}
```

**With CLI (when ENABLE_PAPILIO_OS is defined):**

```cpp
#define ENABLE_PAPILIO_OS
#include <PapilioOS.h>
#include <PapilioWbRegister.h>

PapilioWbRegister reg;

void setup() {
    Serial.begin(115200);
    PapilioOS.begin();
    
    // Configure registers
    reg.configure(0x1000, "STATUS_REG");
    reg.configure(0x1001, "CTRL_REG");
    
    // CLI now has access to these registers
}

void loop() {
    PapilioOS.handle();  // Required for CLI
    
    // Your application logic
    if (!PapilioOS.isInCLIMode()) {
        // Normal operation when not in CLI
        Serial.println("Running...");
    }
}
```

### Important Notes

- **Optional Dependency**: The CLI functionality requires the `papilio_os` library, but it's conditionally compiled. Your code works normally without `ENABLE_PAPILIO_OS` defined.
- **Zero Overhead**: When `ENABLE_PAPILIO_OS` is not defined, there is no code size or runtime penalty.
- **Non-Intrusive**: CLI commands only execute when you explicitly enter CLI mode by typing "papilio" or pressing ESC.

## License
MIT


## Additional files

- `AI_SKILL.md` — machine-readable register map and usage notes for AI assistants.
- `src/` — firmware wrapper `PapilioWbRegister` (small API for read/write).
- `src/*OS.*` — optional Papilio OS plugin when `ENABLE_PAPILIO_OS` is defined.
- `tests/sim/` — includes `tb_wb_register.v` and `run_all_sims.py` (uses `papilio_dev_tools` when available).
- `gateware/constraints/` — example board constraint files.
