// Simple Wishbone register block
// 8-bit data, parameterizable depth. Provides single-cycle ACK for each access.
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
    input  wire [DATA_WIDTH-1:0] wb_dat_i,
    output reg  [DATA_WIDTH-1:0] wb_dat_o,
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
                    regs[wb_adr_i] <= wb_dat_i;
                end else begin
                    wb_dat_o <= regs[wb_adr_i];
                end
            end
        end
    end

endmodule
