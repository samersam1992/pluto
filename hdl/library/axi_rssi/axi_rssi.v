// ============================================================================
// Top module: axi_rssi with true sliding window average (fixed array bound)
// ============================================================================
module axi_rssi #(
  parameter ID = 0
) (
  // adc interface
  (* X_INTERFACE_IGNORE = "true" *) input           adc_clk,
  (* X_INTERFACE_IGNORE = "true" *) input           adc_rst,
  (* X_INTERFACE_IGNORE = "true" *) input           adc_valid,
  (* X_INTERFACE_IGNORE = "true" *) input   [15:0]  adc_data_i,
  (* X_INTERFACE_IGNORE = "true" *) input   [15:0]  adc_data_q,

  // axi interface
  input           s_axi_aclk,
  input           s_axi_aresetn,
  input           s_axi_awvalid,
  input   [15:0]  s_axi_awaddr,
  input   [ 2:0]  s_axi_awprot,
  output          s_axi_awready,
  input           s_axi_wvalid,
  input   [31:0]  s_axi_wdata,
  input   [ 3:0]  s_axi_wstrb,
  output          s_axi_wready,
  output          s_axi_bvalid,
  output  [ 1:0]  s_axi_bresp,
  input           s_axi_bready,
  input           s_axi_arvalid,
  input   [15:0]  s_axi_araddr,
  input   [ 2:0]  s_axi_arprot,
  output          s_axi_arready,
  output          s_axi_rvalid,
  output  [31:0]  s_axi_rdata,
  output  [ 1:0]  s_axi_rresp,
  input           s_axi_rready
);

  // version
  localparam [31:0] PCORE_VERSION = 32'h00010001;

  // internal registers
  reg [31:0] up_scratch = 32'd0;
  reg [31:0] up_rssi_ctrl = 32'h00000081; // [7:4] N, [1] Mode (0:Block, 1:Sliding), [0] Enable
  wire [31:0] up_rssi_val;

  // bus signals
  wire        up_clk;
  wire        up_rstn;
  wire        up_wreq;
  wire [13:0] up_waddr;
  wire [31:0] up_wdata;
  wire        up_rreq;
  wire [13:0] up_raddr;
  reg  [31:0] up_rdata = 32'd0;
  reg         up_wack = 1'b0;
  reg         up_rack = 1'b0;

  assign up_clk = s_axi_aclk;
  assign up_rstn = s_axi_aresetn;

  // axi-lite interface (uses external up_axi module)
  up_axi #(
    .AXI_ADDRESS_WIDTH(16)
  ) i_up_axi (
    .up_rstn (up_rstn),
    .up_clk (up_clk),
    .up_axi_awvalid (s_axi_awvalid),
    .up_axi_awaddr (s_axi_awaddr),
    .up_axi_awready (s_axi_awready),
    .up_axi_wvalid (s_axi_wvalid),
    .up_axi_wdata (s_axi_wdata),
    .up_axi_wstrb (s_axi_wstrb),
    .up_axi_wready (s_axi_wready),
    .up_axi_bvalid (s_axi_bvalid),
    .up_axi_bresp (s_axi_bresp),
    .up_axi_bready (s_axi_bready),
    .up_axi_arvalid (s_axi_arvalid),
    .up_axi_araddr (s_axi_araddr),
    .up_axi_arready (s_axi_arready),
    .up_axi_rvalid (s_axi_rvalid),
    .up_axi_rresp (s_axi_rresp),
    .up_axi_rdata (s_axi_rdata),
    .up_axi_rready (s_axi_rready),
    .up_wreq (up_wreq),
    .up_waddr (up_waddr),
    .up_wdata (up_wdata),
    .up_wack (up_wack),
    .up_rreq (up_rreq),
    .up_raddr (up_raddr),
    .up_rdata (up_rdata),
    .up_rack (up_rack)
  );

  // register write logic
  always @(posedge up_clk) begin
    if (up_rstn == 1'b0) begin
      up_wack <= 1'b0;
      up_scratch <= 32'd0;
      up_rssi_ctrl <= 32'h00000081;
    end else begin
      up_wack <= up_wreq;
      if (up_wreq == 1'b1) begin
        case (up_waddr[11:0])
          12'h002: up_scratch <= up_wdata;
          12'h004: up_rssi_ctrl <= up_wdata;
          default: ;
        endcase
      end
    end
  end

  // register read logic
  always @(posedge up_clk) begin
    if (up_rstn == 1'b0) begin
      up_rack <= 1'b0;
      up_rdata <= 32'd0;
    end else begin
      up_rack <= up_rreq;
      if (up_rreq == 1'b1) begin
        case (up_raddr[11:0])
          12'h000: up_rdata <= PCORE_VERSION;
          12'h001: up_rdata <= ID;
          12'h002: up_rdata <= up_scratch;
          12'h004: up_rdata <= up_rssi_ctrl;
          12'h005: up_rdata <= up_rssi_val;
          default: up_rdata <= 32'd0;
        endcase
      end
    end
  end

  // ADC domain signals
  wire        rssi_enable;
  wire        rssi_mode;
  wire [ 3:0] rssi_n;
  reg  [15:0] adc_data_i_d = 16'd0;
  reg  [15:0] adc_data_q_d = 16'd0;
  reg         adc_valid_d = 1'b0;

  // Synchronize control signals to ADC domain
  up_xfer_cntrl #(
    .DATA_WIDTH(6)
  ) i_rssi_xfer_cntrl (
    .up_rstn (up_rstn),
    .up_clk (up_clk),
    .up_data_cntrl ({up_rssi_ctrl[7:4], up_rssi_ctrl[1], up_rssi_ctrl[0]}),
    .up_xfer_done (),
    .d_rst (adc_rst),
    .d_clk (adc_clk),
    .d_data_cntrl ({rssi_n, rssi_mode, rssi_enable})
  );

  // Power calculation
  reg [31:0] pwr = 32'd0;
  reg        pwr_valid = 1'b0;

  always @(posedge adc_clk) begin
    if (adc_rst == 1'b1) begin
      adc_data_i_d <= 16'd0;
      adc_data_q_d <= 16'd0;
      adc_valid_d <= 1'b0;
      pwr <= 32'd0;
      pwr_valid <= 1'b0;
    end else begin
      adc_data_i_d <= adc_data_i;
      adc_data_q_d <= adc_data_q;
      adc_valid_d <= adc_valid;
      if (adc_valid_d == 1'b1 && rssi_enable == 1'b1) begin
        pwr <= $signed(adc_data_i_d) * $signed(adc_data_i_d) +
               $signed(adc_data_q_d) * $signed(adc_data_q_d);
        pwr_valid <= 1'b1;
      end else begin
        pwr_valid <= 1'b0;
      end
    end
  end

  // ------------------------------------------------------------
  // Averaging logic - true sliding window (boxcar)
  // Maximum buffer depth = 1024 (power of two)
  // ------------------------------------------------------------
  localparam MAX_LEN = 4096;            // fixed buffer size (must be power of two)
  localparam PTR_W = $clog2(MAX_LEN);   // pointer width = 10 bits

  // Block mode registers
  reg [63:0] acc_block = 64'd0;
  reg [31:0] count_block = 32'd0;

  // Sliding window state - fixed-size buffer
  reg [31:0] buffer [0:MAX_LEN-1];      // circular buffer
  reg [PTR_W-1:0] wr_ptr = 0;
  reg [PTR_W:0]   sample_cnt = 0;       // extra bit to reach MAX_LEN
  reg [63:0] sum_slide = 64'd0;
  reg [31:0] rssi_val_adc = 32'd0;

  // Detect changes in control signals
  reg [3:0] rssi_n_d = 4'd0;
  reg       rssi_mode_d = 1'b0;
  reg       rssi_enable_d = 1'b0;

  // Helper integer for block length
  integer L;

  always @(posedge adc_clk) begin
    if (adc_rst == 1'b1) begin
      acc_block <= 64'd0;
      count_block <= 32'd0;
      sum_slide <= 64'd0;
      wr_ptr <= 0;
      sample_cnt <= 0;
      rssi_val_adc <= 32'd0;
      rssi_n_d <= 4'd0;
      rssi_mode_d <= 1'b0;
      rssi_enable_d <= 1'b0;
    end else begin
      rssi_n_d <= rssi_n;
      rssi_mode_d <= rssi_mode;
      rssi_enable_d <= rssi_enable;

      // Reset on control change
      if ((rssi_n != rssi_n_d) || (rssi_mode != rssi_mode_d) || (rssi_enable != rssi_enable_d)) begin
        acc_block <= 64'd0;
        count_block <= 32'd0;
        sum_slide <= 64'd0;
        wr_ptr <= 0;
        sample_cnt <= 0;
        rssi_val_adc <= 32'd0;
      end else if (rssi_enable == 1'b1 && pwr_valid == 1'b1) begin
        L = 1 << rssi_n;   // window length (must be ? MAX_LEN)

        if (rssi_mode == 1'b0) begin
          // Block average
          if (count_block == L - 1) begin
            rssi_val_adc <= (acc_block + pwr) >> rssi_n;
            acc_block <= 64'd0;
            count_block <= 32'd0;
          end else begin
            acc_block <= acc_block + pwr;
            count_block <= count_block + 1'b1;
          end
        end else begin
          // True sliding window (boxcar)
          if (sample_cnt == L) begin
            sum_slide <= sum_slide - buffer[wr_ptr - L[PTR_W-1:0]] + pwr;
          end else begin
            sum_slide <= sum_slide + pwr;
          end
          buffer[wr_ptr] <= pwr;
          wr_ptr <= wr_ptr + 1;

          if (sample_cnt < L) sample_cnt <= sample_cnt + 1;

          if (sample_cnt == L) begin
            rssi_val_adc <= sum_slide >> rssi_n;
          end else begin
            rssi_val_adc <= 32'd0;
          end
        end
      end else if (rssi_enable == 1'b0) begin
        acc_block <= 64'd0;
        count_block <= 32'd0;
        sum_slide <= 64'd0;
        wr_ptr <= 0;
        sample_cnt <= 0;
        rssi_val_adc <= 32'd0;
      end
    end
  end

  // Synchronize RSSI value back to AXI domain
  up_xfer_data #(
    .DATA_WIDTH(32)
  ) i_rssi_xfer_data (
    .up_rstn (up_rstn),
    .up_clk (up_clk),
    .up_data_status (up_rssi_val),
    .d_rst (adc_rst),
    .d_clk (adc_clk),
    .d_data_status (rssi_val_adc)
  );

endmodule