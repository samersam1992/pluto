// ============================================================================
// axi_rssi - RSSI (Received Signal Strength Indicator) with selectable
//            block average or true sliding window (boxcar) average.
//            Compatible with AD9361 16-bit interface (12-bit signed data in [11:0])
// ============================================================================
// Features:
//   - AXI-Lite interface for control and status.
//   - Computes power = I^2 + Q^2 from 16-bit signed ADC samples (AD9361 format).
//   - Configurable window length L = 2^N, with N (0..12) stored in register.
//   - Mode 0: block average (reset every L samples).
//   - Mode 1: true sliding window average (circular buffer + running sum).
//   - Maximum window length = 4096 samples.
//   - Automatic reset of accumulators when control signals change.
//   - Cross-clock domain synchronization for control and result.
//   - Status register provides window_full flag (sliding window has enough samples).
// ============================================================================
// Register Map (AXI-Lite, 32-bit words, byte-addressable):
//   Offset  | Name          | Access | Description
//   --------|---------------|--------|----------------------------------
//   0x00    | REG_VERSION   | R      | Core version [31:0]
//   0x04    | REG_ID        | R      | Core ID (parameter)
//   0x08    | REG_SCRATCH   | R/W    | Scratch register for testing
//   0x10    | REG_CTRL      | R/W    | Control register (see bit fields)
//   0x14    | REG_RESULT    | R      | RSSI result (32-bit unsigned power)
//   0x18    | REG_STATUS    | R      | Status register (bit 0 = window_full)
// ============================================================================
// Control Register (0x0C) Bit Fields:
//   [0]   ENABLE    : 1 = Enable RSSI calculation
//   [1]   MODE      : 0 = Block average, 1 = Sliding window
//   [7:4] N         : Window exponent, length = 2^N (valid: 0..12)
//   [31:8] Reserved : Write 0, ignore on read
// ============================================================================
// Status Register (0x14) Bit Fields:
//   [0]   WINDOW_FULL : 1 = Sliding window has accumulated window_len samples
//   [31:1] Reserved   : Read as 0
// ============================================================================


`timescale 1ns/1ps

module axi_rssi #(
  parameter ID = 0,
  parameter MAX_LEN = 4096           // Must be power of two, max 4096
) (
  // ADC interface (asynchronous to AXI) - 16-bit for AD9361 compatibility
  input                       adc_clk,
  input                       adc_rst,
  input                       adc_valid,
  input          [15:0]       adc_data_i,    // AD9361: signed 12-bit in [11:0]
  input          [15:0]       adc_data_q,

  // AXI-Lite interface (separate clock domain)
  input                       s_axi_aclk,
  input                       s_axi_aresetn,
  
  // AXI-Lite Write Address Channel
  input                       s_axi_awvalid,
  input          [15:0]       s_axi_awaddr,
  input          [2:0]        s_axi_awprot,
  output                      s_axi_awready,
  
  // AXI-Lite Write Data Channel
  input                       s_axi_wvalid,
  input          [31:0]       s_axi_wdata,
  input          [3:0]        s_axi_wstrb,
  output                      s_axi_wready,
  
  // AXI-Lite Write Response Channel
  output                      s_axi_bvalid,
  output         [1:0]        s_axi_bresp,
  input                       s_axi_bready,
  
  // AXI-Lite Read Address Channel
  input                       s_axi_arvalid,
  input          [15:0]       s_axi_araddr,
  input          [2:0]        s_axi_arprot,
  output                      s_axi_arready,
  
  // AXI-Lite Read Data Channel
  output                      s_axi_rvalid,
  output         [31:0]       s_axi_rdata,
  output         [1:0]        s_axi_rresp,
  input                       s_axi_rready,
  
  // Optional debug outputs
  output         [31:0]       rssi_debug_count,
  output                      rssi_window_full
);

  // ==========================================================================
  // Local Parameters & Constants
  // ==========================================================================
  localparam [31:0] PCORE_VERSION = 32'h00010003;  // Version 1.3
  localparam PTR_W = $clog2(MAX_LEN);              // Pointer width for circular buffer
  localparam BUF_DEPTH = MAX_LEN;                  // Buffer depth (power of 2)
  
  // Control register bit fields
  localparam CTRL_ENABLE_BIT = 0;
  localparam CTRL_MODE_BIT   = 1;
  localparam CTRL_N_LSB      = 4;
  localparam CTRL_N_MSB      = 7;

  // ==========================================================================
  // Internal Signals & Registers
  // ==========================================================================
  
  // AXI register storage
  reg [31:0] reg_scratch = 32'd0;
  reg [31:0] reg_ctrl    = 32'h000000a1;  // Default: enable=1, mode=1, N=4
  reg [31:0] reg_status  = 32'd0;         // Read-only status register
  // CDC signals
  wire [31:0] rssi_result_adc;             // RSSI result from ADC domain
  wire        rssi_window_full_axi;        // Synchronized window_full to AXI domain

  
  // AXI internal bus signals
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

  assign up_clk  = s_axi_aclk;
  assign up_rstn = s_axi_aresetn;

  // ==========================================================================
  // AXI-Lite to Internal Register Bridge
  // ==========================================================================
  up_axi #(
    .AXI_ADDRESS_WIDTH(16)
  ) i_up_axi (
    .up_rstn        (up_rstn),
    .up_clk         (up_clk),
    .up_axi_awvalid (s_axi_awvalid),
    .up_axi_awaddr  (s_axi_awaddr),
    .up_axi_awready (s_axi_awready),
    .up_axi_wvalid  (s_axi_wvalid),
    .up_axi_wdata   (s_axi_wdata),
    .up_axi_wstrb   (s_axi_wstrb),
    .up_axi_wready  (s_axi_wready),
    .up_axi_bvalid  (s_axi_bvalid),
    .up_axi_bresp   (s_axi_bresp),
    .up_axi_bready  (s_axi_bready),
    .up_axi_arvalid (s_axi_arvalid),
    .up_axi_araddr  (s_axi_araddr),
    .up_axi_arready (s_axi_arready),
    .up_axi_rvalid  (s_axi_rvalid),
    .up_axi_rresp   (s_axi_rresp),
    .up_axi_rdata   (s_axi_rdata),
    .up_axi_rready  (s_axi_rready),
    .up_wreq        (up_wreq),
    .up_waddr       (up_waddr),
    .up_wdata       (up_wdata),
    .up_wack        (up_wack),
    .up_rreq        (up_rreq),
    .up_raddr       (up_raddr),
    .up_rdata       (up_rdata),
    .up_rack        (up_rack)
  );

  // ==========================================================================
  // Register Write Logic (AXI Clock Domain)
  // ==========================================================================
  always @(posedge up_clk) begin
    if (!up_rstn) begin
      up_wack    <= 1'b0;
      reg_scratch <= 32'd0;
      reg_ctrl    <= 32'h000000a1;  // Default: enable=1, mode=1 (block), N=1 (len=10)
    end else begin
      up_wack <= up_wreq;
      if (up_wreq) begin
        case (up_waddr[3:0])  // up_waddr is word-aligned (byte_addr >> 2)
          4'h2: reg_scratch <= up_wdata; // 0x008
          4'h4: reg_ctrl    <= up_wdata; // 0x010
          default: ;
        endcase
      end
    end
  end

  // ==========================================================================
  // Register Read Logic (AXI Clock Domain)
  // ==========================================================================
  always @(posedge up_clk) begin
    if (!up_rstn) begin
      up_rack  <= 1'b0;
      up_rdata <= 32'd0;
    end else begin
      up_rack <= up_rreq;
      if (up_rreq) begin
        case (up_raddr[3:0])
          4'h0: up_rdata <= PCORE_VERSION;    // 0x000
          4'h1: up_rdata <= ID;               // 0x004
          4'h2: up_rdata <= reg_scratch;      // 0x008
          4'h4: up_rdata <= reg_ctrl;         // 0x010
          4'h5: up_rdata <= rssi_result_adc;  // 0x014
          4'h6: up_rdata <= reg_status;       // 0x18  (window_full in bit 0)

          default: up_rdata <= 32'd0;
        endcase
      end
    end
  end

  // ==========================================================================
  // Control Signals: Synchronize from AXI domain to ADC domain
  // ==========================================================================
  wire        rssi_enable;
  wire        rssi_mode;
  wire [3:0]  rssi_n;

  // Pack control bits: {N[3:0], mode, enable}
  wire [5:0] ctrl_packed = {
    reg_ctrl[CTRL_N_MSB:CTRL_N_LSB], 
    reg_ctrl[CTRL_MODE_BIT], 
    reg_ctrl[CTRL_ENABLE_BIT]
  };

  up_xfer_cntrl #(
    .DATA_WIDTH(6)
  ) i_ctrl_sync (
    .up_rstn        (up_rstn),
    .up_clk         (up_clk),
    .up_data_cntrl  (ctrl_packed),
    .up_xfer_done   (),
    .d_rst          (adc_rst),
    .d_clk          (adc_clk),
    .d_data_cntrl   ({rssi_n, rssi_mode, rssi_enable})
  );




// ==========================================================================
  // Status Register Update (AXI Clock Domain)
  // ==========================================================================
  always @(posedge up_clk) begin
    if (!up_rstn)
      reg_status <= 32'd0;
    else
      reg_status <= {31'd0, rssi_window_full_axi};
  end

  // ==========================================================================
  // Synchronize rssi_window_full from ADC to AXI domain
  // ==========================================================================
  up_xfer_data #(
    .DATA_WIDTH(1)
  ) i_window_full_sync (
    .up_rstn        (up_rstn),
    .up_clk         (up_clk),
    .up_data_status (rssi_window_full_axi),
    .d_rst          (adc_rst),
    .d_clk          (adc_clk),
    .d_data_status  (rssi_window_full)
  );
  
  // ==========================================================================
  // ADC Data Processing: Extract 16-bit signed
  // ==========================================================================
  // AD9361 data path usually provides 16-bit signed data (from ad_datafmt)
  // Even if only 12 bits are used, they are sign-extended to 16 bits.
  
  reg  [15:0] adc_i_d = 16'd0;
  reg  [15:0] adc_q_d = 16'd0;
  reg         adc_val_d = 1'b0;
  reg  [31:0] power_sample = 32'd0;
  reg         power_valid = 1'b0;
  

  always @(posedge adc_clk) begin
    if (adc_rst) begin
      adc_i_d      <= 16'd0;
      adc_q_d      <= 16'd0;
      adc_val_d    <= 1'b0;
      power_sample <= 32'd0;
      power_valid  <= 1'b0;
    end else begin
      
      adc_i_d   <= adc_data_i;
      adc_q_d   <= adc_data_q;
      adc_val_d <= adc_valid;
      
      if (adc_val_d && rssi_enable) begin
        // Signed multiplication: result fits in 31 bits, store in 32-bit
        power_sample <= $signed(adc_i_d) * $signed(adc_i_d) + 
                        $signed(adc_q_d) * $signed(adc_q_d);
        power_valid  <= 1'b1;
      end else begin
        power_valid <= 1'b0;
      end
    end
  end

  // ==========================================================================
  // Averaging Engine: Block or Sliding Window (Boxcar Filter)
  // ==========================================================================
  // Block mode registers
  reg [63:0] acc_block   = 64'd0;
  reg [15:0] count_block = 16'd0;
  
  // Sliding window state - circular buffer of power values
  // Formula: sum[n] = sum[n-1] + power[n] - power[n-W]
  reg [31:0]          buffer [0:MAX_LEN-1];  // x(n) history
  reg [PTR_W-1:0]     wr_ptr      = 0;
  reg [15:0]          sample_cnt  = 0;
  reg [63:0]          sum_slide   = 64'd0;
  
  // Output register
  reg [31:0]          rssi_val_adc = 32'd0;
  
  // Control change detection
  reg [3:0] rssi_n_d      = 4'd0;
  reg       rssi_mode_d   = 1'b0;
  reg       rssi_enable_d = 1'b0;
  reg       rssi_enable_prev = 1'b0;   // for falling edge detection
  
  // Window length combinatorial
  wire [15:0] window_len = 16'd1 << rssi_n;
  
  // Oldest sample index: (wr_ptr - window_len) mod MAX_LEN
  wire [PTR_W-1:0] rd_ptr = wr_ptr - window_len[PTR_W-1:0];
  wire [31:0] oldest_sample = buffer[rd_ptr];

  // Debug outputs
  assign rssi_debug_count = sample_cnt;
  assign rssi_window_full = (sample_cnt >= window_len);

  always @(posedge adc_clk) begin
    if (adc_rst) begin
      // Asynchronous reset
      acc_block    <= 64'd0;
      count_block  <= 16'd0;
      sum_slide    <= 64'd0;
      wr_ptr       <= 0;
      sample_cnt   <= 0;
      rssi_val_adc <= 32'd0;
      rssi_n_d     <= 4'd0;
      rssi_mode_d  <= 1'b0;
      rssi_enable_d<= 1'b0;
      rssi_enable_prev<= 1'b0;
    end else begin
      // Latch previous control for change detection
      rssi_n_d      <= rssi_n;
      rssi_mode_d   <= rssi_mode;
      rssi_enable_d <= rssi_enable;
      rssi_enable_prev<= rssi_enable_d;   // one-cycle delayed for edge detect
      

//      // Reset accumulators on control change or disable
//      if ((rssi_n != rssi_n_d) || (rssi_mode != rssi_mode_d) || 
//          (rssi_enable != rssi_enable_d) || !rssi_enable) begin
//            acc_block    <= 64'd0;
//            count_block  <= 16'd0;
//            sum_slide    <= 64'd0;
//            wr_ptr       <= 0;
//            sample_cnt   <= 0;
//            rssi_val_adc <= 32'd0;
//      end
      
            // Reset condition:
      // 1. Any control parameter (N or MODE) changed
      // 2. Falling edge of ENABLE (disable event)
      // Note: No continuous reset when disabled.
      if ((rssi_n != rssi_n_d) || (rssi_mode != rssi_mode_d) ||
          (rssi_enable_d && !rssi_enable_prev)) begin
            acc_block    <= 64'd0;
            count_block  <= 16'd0;
            sum_slide    <= 64'd0;
            wr_ptr       <= 0;
            sample_cnt   <= 0;
            rssi_val_adc <= 32'd0;
      end
      
      
      
      
      
      else if (power_valid) begin
        if (!rssi_mode) begin
          // ===== BLOCK AVERAGE MODE =====
          if (count_block == window_len - 1) begin
            // Output average and reset
            rssi_val_adc <= (acc_block + power_sample) >> rssi_n;
            acc_block    <= 64'd0;
            count_block  <= 16'd0;
          end else begin
            acc_block   <= acc_block + power_sample;
            count_block <= count_block + 1'b1;
          end
        end else begin
          // ===== SLIDING WINDOW (BOXCAR) MODE =====
          // y(n) = x(n) + y(n-1) - x(n-W)
          
          // 1. Write new sample x(n) to buffer
          buffer[wr_ptr] <= power_sample;
          
          // 2. Update sum y(n)
          if (sample_cnt >= window_len) begin
            // Buffer full: subtract oldest x(n-W) and add newest x(n)
            sum_slide <= sum_slide + power_sample - oldest_sample;
          end else begin
            // Still filling: just add x(n)
            sum_slide <= sum_slide + power_sample;
          end
          
          // 3. Advance pointers and counter
          wr_ptr <= wr_ptr + 1'b1;
          if (sample_cnt < window_len) begin
            sample_cnt <= sample_cnt + 1'b1;
          end
          
          // 4. Output average y(n)/W
          if (sample_cnt >= window_len) begin
            rssi_val_adc <= sum_slide >> rssi_n;
          end else begin
            // Optional: output current partial average
            rssi_val_adc <= 32'd0; 
          end
        end
      end
    end
  end

  // ==========================================================================
  // Synchronize RSSI Result to AXI Clock Domain
  // ==========================================================================
  up_xfer_data #(
    .DATA_WIDTH(32)
  ) i_result_sync (
    .up_rstn        (up_rstn),
    .up_clk         (up_clk),
    .up_data_status (rssi_result_adc),
    .d_rst          (adc_rst),
    .d_clk          (adc_clk),
    .d_data_status  (rssi_val_adc)
  );

endmodule









