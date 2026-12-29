`timescale 1ns/1ps
// Self-checking testbench for wb_register_block (8-bit registers, 16 deep).
module tb_wb_register;
    reg clk = 0;
    reg rst = 1;
    reg  [3:0]  wb_adr_i = 0;
    reg  [31:0] wb_dat_i = 0;
    wire [31:0] wb_dat_o;
    reg  [3:0]  wb_sel_i = 4'h1;
    reg         wb_we_i = 0, wb_cyc_i = 0, wb_stb_i = 0;
    wire        wb_ack_o;
    integer errors = 0;
    integer i;
    reg [31:0] rd;

    wb_register_block #(.ADDR_WIDTH(4), .DATA_WIDTH(8)) dut (
        .clk(clk), .rst(rst),
        .wb_adr_i(wb_adr_i), .wb_dat_i(wb_dat_i), .wb_dat_o(wb_dat_o),
        .wb_sel_i(wb_sel_i), .wb_we_i(wb_we_i), .wb_cyc_i(wb_cyc_i),
        .wb_stb_i(wb_stb_i), .wb_ack_o(wb_ack_o)
    );

    always #5 clk = ~clk;

    task wb_write(input [3:0] a, input [7:0] d);
        begin
            @(negedge clk);
            wb_adr_i = a; wb_dat_i = {24'h0, d}; wb_sel_i = 4'h1;
            wb_we_i = 1; wb_cyc_i = 1; wb_stb_i = 1;
            @(posedge clk);
            while (!wb_ack_o) @(posedge clk);
            @(negedge clk);
            wb_cyc_i = 0; wb_stb_i = 0; wb_we_i = 0;
            @(negedge clk);
        end
    endtask

    task wb_read(input [3:0] a, output [31:0] d);
        begin
            @(negedge clk);
            wb_adr_i = a; wb_we_i = 0; wb_cyc_i = 1; wb_stb_i = 1;
            @(posedge clk);
            while (!wb_ack_o) @(posedge clk);
            #1 d = wb_dat_o;
            @(negedge clk);
            wb_cyc_i = 0; wb_stb_i = 0;
            @(negedge clk);
        end
    endtask

    initial begin
        $display("Starting tb_wb_register");
        repeat (4) @(posedge clk);
        rst = 0;
        repeat (2) @(posedge clk);

        // Reset value
        for (i = 0; i < 16; i = i + 1) begin
            wb_read(i[3:0], rd);
            if (rd !== 32'h0) begin $display("ERROR: reg %0d reset value 0x%08X", i, rd); errors = errors + 1; end
        end

        // Write/readback of every register
        for (i = 0; i < 16; i = i + 1) wb_write(i[3:0], 8'hA0 + i[7:0]);
        for (i = 0; i < 16; i = i + 1) begin
            wb_read(i[3:0], rd);
            if (rd !== (32'hA0 + i)) begin $display("ERROR: reg %0d got 0x%08X", i, rd); errors = errors + 1; end
        end

        // wb_sel_i[0] low must block the write
        @(negedge clk);
        wb_adr_i = 4'd3; wb_dat_i = 32'hFF; wb_sel_i = 4'h0;
        wb_we_i = 1; wb_cyc_i = 1; wb_stb_i = 1;
        @(posedge clk); while (!wb_ack_o) @(posedge clk);
        @(negedge clk); wb_cyc_i = 0; wb_stb_i = 0; wb_we_i = 0; wb_sel_i = 4'h1;
        wb_read(4'd3, rd);
        if (rd !== 32'hA3) begin $display("ERROR: write with sel=0 changed reg 3 (0x%08X)", rd); errors = errors + 1; end

        // Reset clears registers
        rst = 1; repeat (2) @(posedge clk); rst = 0; repeat (2) @(posedge clk);
        wb_read(4'd3, rd);
        if (rd !== 32'h0) begin $display("ERROR: reg 3 not cleared by reset (0x%08X)", rd); errors = errors + 1; end

        if (errors == 0) $display("tb_wb_register: ALL TESTS PASSED");
        else             $display("tb_wb_register: %0d ERRORS", errors);
        $finish;
    end

    initial begin #200000; $display("tb_wb_register: TIMEOUT"); $finish; end
endmodule
