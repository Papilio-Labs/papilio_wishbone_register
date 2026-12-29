# Gateware: papilio_wishbone_register

`wb_register_block.v` is the canonical (and only) module.

| Parameter | Default | Meaning |
|-----------|---------|---------|
| `ADDR_WIDTH` | 4 | Address bits, depth = 2^ADDR_WIDTH registers |
| `DATA_WIDTH` | 8 | Stored bits per register (8, 16, 24 or 32) |
| `RESET_VALUE` | 0 | Value of every register after reset |

| Port | Dir | Description |
|------|-----|-------------|
| `clk`, `rst` | in | Clock and active-high synchronous reset |
| `wb_adr_i[ADDR_WIDTH-1:0]` | in | Register address |
| `wb_dat_i[31:0]` | in | Write data (low `DATA_WIDTH` bits used) |
| `wb_dat_o[31:0]` | out | Read data, zero-extended |
| `wb_sel_i[3:0]` | in | Byte lanes to write (lane 0 for 8-bit registers) |
| `wb_we_i`, `wb_cyc_i`, `wb_stb_i` | in | Classic Wishbone control |
| `wb_ack_o` | out | One-clock acknowledge, one clock after the request |

Constraints: none (no external pins).

Simulation: `../tests/sim` (`python run_all_sims.py`).
