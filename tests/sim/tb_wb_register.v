`timescale 1ns/1ps

module tb_wb_register;
    reg clk = 0;
    reg rst = 1;

    // Wishbone signals
    reg [3:0] wb_adr_i;
    reg [7:0] wb_dat_i;
    wire [7:0] wb_dat_o;
    reg wb_we_i;
    reg wb_cyc_i;
    reg wb_stb_i;
    wire wb_ack_o;

    // Instantiate DUT
    wb_register_block #(.ADDR_WIDTH(4), .DATA_WIDTH(8)) dut (
        .clk(clk),
        .rst(rst),
        .wb_adr_i(wb_adr_i),
        .wb_dat_i(wb_dat_i),
        .wb_dat_o(wb_dat_o),
        .wb_we_i(wb_we_i),
        .wb_cyc_i(wb_cyc_i),
        .wb_stb_i(wb_stb_i),
        .wb_ack_o(wb_ack_o)
    );

    // Clock
    always #5 clk = ~clk;

    initial begin
        $display("Starting tb_wb_register");
        // initial reset
        rst = 1; #20; rst = 0; #20;

        // write value 0x5A to address 3
        wb_adr_i = 4'd3;
        wb_dat_i = 8'h5A;
        wb_we_i = 1;
        wb_cyc_i = 1;
        wb_stb_i = 1;
        @(posedge clk);
        @(posedge clk);
        wb_cyc_i = 0; wb_stb_i = 0; wb_we_i = 0;

        // read back address 3
        wb_adr_i = 4'd3;
        wb_cyc_i = 1;
        wb_stb_i = 1;
        @(posedge clk);
        @(posedge clk);
        $display("Read back: 0x%02X", wb_dat_o);

        $display("tb_wb_register complete");
        $finish;
    end

endmodule
