// SPDX-License-Identifier: MIT
// Simple Wishbone register block
// Parameterizable data width and depth. Provides single-cycle ACK for each access.
// Always presents a 32-bit Wishbone bus interface; internal storage uses DATA_WIDTH.
// Supports wb_sel_i byte lane selection for partial writes.
// Intended for bring-up and SPI-to-Wishbone bridge testing.

module wb_register_block #(
    parameter ADDR_WIDTH = 4,               // 16 registers by default
    parameter DATA_WIDTH = 8,
    parameter RESET_VALUE = 0
) (
    input  wire                  clk,
    input  wire                  rst,

    // Wishbone interface (classic single-cycle acknowledge)
    input  wire [ADDR_WIDTH-1:0] wb_adr_i,
    input  wire [31:0]           wb_dat_i,      // Always 32-bit on bus
    output reg  [31:0]           wb_dat_o,      // Always 32-bit on bus
    input  wire [3:0]            wb_sel_i,      // Byte lane select (4 bits for 32-bit bus)
    input  wire                  wb_we_i,
    input  wire                  wb_cyc_i,
    input  wire                  wb_stb_i,
    output reg                   wb_ack_o
);

    localparam DEPTH = (1 << ADDR_WIDTH);

    reg [DATA_WIDTH-1:0] regs [0:DEPTH-1];

    integer i;
    always @(posedge clk) begin
        if (rst) begin
            wb_ack_o <= 1'b0;
            wb_dat_o <= {DATA_WIDTH{1'b0}};
            for (i = 0; i < DEPTH; i = i + 1) begin
                regs[i] <= RESET_VALUE[DATA_WIDTH-1:0];
            end
        end else begin
            // Default deassert ack
            wb_ack_o <= 1'b0;

            if (wb_cyc_i && wb_stb_i && !wb_ack_o) begin
                // One-cycle acknowledge for each request
                wb_ack_o <= 1'b1;

                if (wb_we_i) begin
                    // Byte lane write based on wb_sel_i
                    // Generate byte-wise writes based on DATA_WIDTH parameter
                    if (DATA_WIDTH == 8) begin
                        if (wb_sel_i[0]) regs[wb_adr_i] <= wb_dat_i;
                    end else if (DATA_WIDTH == 16) begin
                        if (wb_sel_i[0]) regs[wb_adr_i][7:0]  <= wb_dat_i[7:0];
                        if (wb_sel_i[1]) regs[wb_adr_i][15:8] <= wb_dat_i[15:8];
                    end else if (DATA_WIDTH == 24) begin
                        if (wb_sel_i[0]) regs[wb_adr_i][7:0]   <= wb_dat_i[7:0];
                        if (wb_sel_i[1]) regs[wb_adr_i][15:8]  <= wb_dat_i[15:8];
                        if (wb_sel_i[2]) regs[wb_adr_i][23:16] <= wb_dat_i[23:16];
                    end else if (DATA_WIDTH == 32) begin
                        if (wb_sel_i[0]) regs[wb_adr_i][7:0]   <= wb_dat_i[7:0];
                        if (wb_sel_i[1]) regs[wb_adr_i][15:8]  <= wb_dat_i[15:8];
                        if (wb_sel_i[2]) regs[wb_adr_i][23:16] <= wb_dat_i[23:16];
                        if (wb_sel_i[3]) regs[wb_adr_i][31:24] <= wb_dat_i[31:24];
                    end
                end else begin
                    // Zero-extend to 32 bits for bus compatibility
                    wb_dat_o <= {{(32-DATA_WIDTH){1'b0}}, regs[wb_adr_i]};
                end
            end
        end
    end

endmodule
