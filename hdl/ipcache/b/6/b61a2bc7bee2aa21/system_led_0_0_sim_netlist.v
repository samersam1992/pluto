// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// --------------------------------------------------------------------------------
// Tool Version: Vivado v.2022.2 (lin64) Build 3671981 Fri Oct 14 04:59:54 MDT 2022
// Date        : Mon Jul 15 03:44:53 2024
// Host        : user-B365-HD3 running 64-bit Ubuntu 20.04.6 LTS
// Command     : write_verilog -force -mode funcsim -rename_top decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix -prefix
//               decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix_ system_led_0_0_sim_netlist.v
// Design      : system_led_0_0
// Purpose     : This verilog netlist is a functional simulation representation of the design and should not be modified
//               or synthesized. This netlist cannot be used for SDF annotated simulation.
// Device      : xc7z010clg225-1
// --------------------------------------------------------------------------------
`timescale 1 ps / 1 ps

module decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix_led
   (BLINK,
    CLK);
  output BLINK;
  input CLK;

  wire BLINK;
  wire BLINK_0;
  wire BLINK_i_1_n_0;
  wire CLK;
  wire [31:0]p_1_in;
  wire [31:0]rCnt;
  wire rCnt0_carry__0_n_0;
  wire rCnt0_carry__0_n_1;
  wire rCnt0_carry__0_n_2;
  wire rCnt0_carry__0_n_3;
  wire rCnt0_carry__1_n_0;
  wire rCnt0_carry__1_n_1;
  wire rCnt0_carry__1_n_2;
  wire rCnt0_carry__1_n_3;
  wire rCnt0_carry__2_n_0;
  wire rCnt0_carry__2_n_1;
  wire rCnt0_carry__2_n_2;
  wire rCnt0_carry__2_n_3;
  wire rCnt0_carry__3_n_0;
  wire rCnt0_carry__3_n_1;
  wire rCnt0_carry__3_n_2;
  wire rCnt0_carry__3_n_3;
  wire rCnt0_carry__4_n_0;
  wire rCnt0_carry__4_n_1;
  wire rCnt0_carry__4_n_2;
  wire rCnt0_carry__4_n_3;
  wire rCnt0_carry__5_n_0;
  wire rCnt0_carry__5_n_1;
  wire rCnt0_carry__5_n_2;
  wire rCnt0_carry__5_n_3;
  wire rCnt0_carry__6_n_2;
  wire rCnt0_carry__6_n_3;
  wire rCnt0_carry_n_0;
  wire rCnt0_carry_n_1;
  wire rCnt0_carry_n_2;
  wire rCnt0_carry_n_3;
  wire \rCnt[31]_i_2_n_0 ;
  wire \rCnt[31]_i_3_n_0 ;
  wire \rCnt[31]_i_4_n_0 ;
  wire \rCnt[31]_i_5_n_0 ;
  wire \rCnt[31]_i_6_n_0 ;
  wire \rCnt[31]_i_7_n_0 ;
  wire [3:2]NLW_rCnt0_carry__6_CO_UNCONNECTED;
  wire [3:3]NLW_rCnt0_carry__6_O_UNCONNECTED;

  LUT2 #(
    .INIT(4'h6)) 
    BLINK_i_1
       (.I0(BLINK_0),
        .I1(BLINK),
        .O(BLINK_i_1_n_0));
  FDRE #(
    .INIT(1'b0)) 
    BLINK_reg
       (.C(CLK),
        .CE(1'b1),
        .D(BLINK_i_1_n_0),
        .Q(BLINK),
        .R(1'b0));
  (* ADDER_THRESHOLD = "35" *) 
  CARRY4 rCnt0_carry
       (.CI(1'b0),
        .CO({rCnt0_carry_n_0,rCnt0_carry_n_1,rCnt0_carry_n_2,rCnt0_carry_n_3}),
        .CYINIT(rCnt[0]),
        .DI({1'b0,1'b0,1'b0,1'b0}),
        .O(p_1_in[4:1]),
        .S(rCnt[4:1]));
  (* ADDER_THRESHOLD = "35" *) 
  CARRY4 rCnt0_carry__0
       (.CI(rCnt0_carry_n_0),
        .CO({rCnt0_carry__0_n_0,rCnt0_carry__0_n_1,rCnt0_carry__0_n_2,rCnt0_carry__0_n_3}),
        .CYINIT(1'b0),
        .DI({1'b0,1'b0,1'b0,1'b0}),
        .O(p_1_in[8:5]),
        .S(rCnt[8:5]));
  (* ADDER_THRESHOLD = "35" *) 
  CARRY4 rCnt0_carry__1
       (.CI(rCnt0_carry__0_n_0),
        .CO({rCnt0_carry__1_n_0,rCnt0_carry__1_n_1,rCnt0_carry__1_n_2,rCnt0_carry__1_n_3}),
        .CYINIT(1'b0),
        .DI({1'b0,1'b0,1'b0,1'b0}),
        .O(p_1_in[12:9]),
        .S(rCnt[12:9]));
  (* ADDER_THRESHOLD = "35" *) 
  CARRY4 rCnt0_carry__2
       (.CI(rCnt0_carry__1_n_0),
        .CO({rCnt0_carry__2_n_0,rCnt0_carry__2_n_1,rCnt0_carry__2_n_2,rCnt0_carry__2_n_3}),
        .CYINIT(1'b0),
        .DI({1'b0,1'b0,1'b0,1'b0}),
        .O(p_1_in[16:13]),
        .S(rCnt[16:13]));
  (* ADDER_THRESHOLD = "35" *) 
  CARRY4 rCnt0_carry__3
       (.CI(rCnt0_carry__2_n_0),
        .CO({rCnt0_carry__3_n_0,rCnt0_carry__3_n_1,rCnt0_carry__3_n_2,rCnt0_carry__3_n_3}),
        .CYINIT(1'b0),
        .DI({1'b0,1'b0,1'b0,1'b0}),
        .O(p_1_in[20:17]),
        .S(rCnt[20:17]));
  (* ADDER_THRESHOLD = "35" *) 
  CARRY4 rCnt0_carry__4
       (.CI(rCnt0_carry__3_n_0),
        .CO({rCnt0_carry__4_n_0,rCnt0_carry__4_n_1,rCnt0_carry__4_n_2,rCnt0_carry__4_n_3}),
        .CYINIT(1'b0),
        .DI({1'b0,1'b0,1'b0,1'b0}),
        .O(p_1_in[24:21]),
        .S(rCnt[24:21]));
  (* ADDER_THRESHOLD = "35" *) 
  CARRY4 rCnt0_carry__5
       (.CI(rCnt0_carry__4_n_0),
        .CO({rCnt0_carry__5_n_0,rCnt0_carry__5_n_1,rCnt0_carry__5_n_2,rCnt0_carry__5_n_3}),
        .CYINIT(1'b0),
        .DI({1'b0,1'b0,1'b0,1'b0}),
        .O(p_1_in[28:25]),
        .S(rCnt[28:25]));
  (* ADDER_THRESHOLD = "35" *) 
  CARRY4 rCnt0_carry__6
       (.CI(rCnt0_carry__5_n_0),
        .CO({NLW_rCnt0_carry__6_CO_UNCONNECTED[3:2],rCnt0_carry__6_n_2,rCnt0_carry__6_n_3}),
        .CYINIT(1'b0),
        .DI({1'b0,1'b0,1'b0,1'b0}),
        .O({NLW_rCnt0_carry__6_O_UNCONNECTED[3],p_1_in[31:29]}),
        .S({1'b0,rCnt[31:29]}));
  (* SOFT_HLUTNM = "soft_lutpair0" *) 
  LUT1 #(
    .INIT(2'h1)) 
    \rCnt[0]_i_1 
       (.I0(rCnt[0]),
        .O(p_1_in[0]));
  LUT6 #(
    .INIT(64'h8000000000000000)) 
    \rCnt[31]_i_1 
       (.I0(\rCnt[31]_i_2_n_0 ),
        .I1(\rCnt[31]_i_3_n_0 ),
        .I2(\rCnt[31]_i_4_n_0 ),
        .I3(\rCnt[31]_i_5_n_0 ),
        .I4(\rCnt[31]_i_6_n_0 ),
        .I5(\rCnt[31]_i_7_n_0 ),
        .O(BLINK_0));
  (* SOFT_HLUTNM = "soft_lutpair0" *) 
  LUT2 #(
    .INIT(4'h1)) 
    \rCnt[31]_i_2 
       (.I0(rCnt[0]),
        .I1(rCnt[1]),
        .O(\rCnt[31]_i_2_n_0 ));
  LUT6 #(
    .INIT(64'h0000000000000001)) 
    \rCnt[31]_i_3 
       (.I0(rCnt[4]),
        .I1(rCnt[5]),
        .I2(rCnt[2]),
        .I3(rCnt[3]),
        .I4(rCnt[7]),
        .I5(rCnt[6]),
        .O(\rCnt[31]_i_3_n_0 ));
  LUT6 #(
    .INIT(64'h0000000000000001)) 
    \rCnt[31]_i_4 
       (.I0(rCnt[10]),
        .I1(rCnt[11]),
        .I2(rCnt[8]),
        .I3(rCnt[9]),
        .I4(rCnt[13]),
        .I5(rCnt[12]),
        .O(\rCnt[31]_i_4_n_0 ));
  LUT6 #(
    .INIT(64'h0000000000000001)) 
    \rCnt[31]_i_5 
       (.I0(rCnt[16]),
        .I1(rCnt[17]),
        .I2(rCnt[14]),
        .I3(rCnt[15]),
        .I4(rCnt[19]),
        .I5(rCnt[18]),
        .O(\rCnt[31]_i_5_n_0 ));
  LUT6 #(
    .INIT(64'h0000000100000000)) 
    \rCnt[31]_i_6 
       (.I0(rCnt[22]),
        .I1(rCnt[23]),
        .I2(rCnt[20]),
        .I3(rCnt[21]),
        .I4(rCnt[25]),
        .I5(rCnt[24]),
        .O(\rCnt[31]_i_6_n_0 ));
  LUT6 #(
    .INIT(64'h0000000000000001)) 
    \rCnt[31]_i_7 
       (.I0(rCnt[28]),
        .I1(rCnt[29]),
        .I2(rCnt[26]),
        .I3(rCnt[27]),
        .I4(rCnt[31]),
        .I5(rCnt[30]),
        .O(\rCnt[31]_i_7_n_0 ));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[0] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[0]),
        .Q(rCnt[0]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[10] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[10]),
        .Q(rCnt[10]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[11] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[11]),
        .Q(rCnt[11]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[12] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[12]),
        .Q(rCnt[12]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[13] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[13]),
        .Q(rCnt[13]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[14] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[14]),
        .Q(rCnt[14]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[15] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[15]),
        .Q(rCnt[15]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[16] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[16]),
        .Q(rCnt[16]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[17] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[17]),
        .Q(rCnt[17]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[18] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[18]),
        .Q(rCnt[18]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[19] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[19]),
        .Q(rCnt[19]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[1] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[1]),
        .Q(rCnt[1]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[20] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[20]),
        .Q(rCnt[20]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[21] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[21]),
        .Q(rCnt[21]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[22] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[22]),
        .Q(rCnt[22]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[23] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[23]),
        .Q(rCnt[23]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[24] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[24]),
        .Q(rCnt[24]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[25] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[25]),
        .Q(rCnt[25]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[26] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[26]),
        .Q(rCnt[26]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[27] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[27]),
        .Q(rCnt[27]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[28] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[28]),
        .Q(rCnt[28]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[29] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[29]),
        .Q(rCnt[29]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[2] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[2]),
        .Q(rCnt[2]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[30] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[30]),
        .Q(rCnt[30]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[31] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[31]),
        .Q(rCnt[31]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[3] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[3]),
        .Q(rCnt[3]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[4] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[4]),
        .Q(rCnt[4]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[5] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[5]),
        .Q(rCnt[5]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[6] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[6]),
        .Q(rCnt[6]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[7] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[7]),
        .Q(rCnt[7]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[8] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[8]),
        .Q(rCnt[8]),
        .R(BLINK_0));
  FDRE #(
    .INIT(1'b0)) 
    \rCnt_reg[9] 
       (.C(CLK),
        .CE(1'b1),
        .D(p_1_in[9]),
        .Q(rCnt[9]),
        .R(BLINK_0));
endmodule

(* CHECK_LICENSE_TYPE = "system_led_0_0,led,{}" *) (* DowngradeIPIdentifiedWarnings = "yes" *) (* IP_DEFINITION_SOURCE = "module_ref" *) 
(* X_CORE_INFO = "led,Vivado 2022.2" *) 
(* NotValidForBitStream *)
module decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix
   (CLK,
    BLINK);
  (* X_INTERFACE_INFO = "xilinx.com:signal:clock:1.0 CLK CLK" *) (* X_INTERFACE_PARAMETER = "XIL_INTERFACENAME CLK, FREQ_HZ 100000000, FREQ_TOLERANCE_HZ 0, PHASE 0.0, CLK_DOMAIN system_sys_ps7_0_FCLK_CLK0, INSERT_VIP 0" *) input CLK;
  output BLINK;

  wire BLINK;
  wire CLK;

  decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix_led inst
       (.BLINK(BLINK),
        .CLK(CLK));
endmodule
`ifndef GLBL
`define GLBL
`timescale  1 ps / 1 ps

module glbl ();

    parameter ROC_WIDTH = 100000;
    parameter TOC_WIDTH = 0;
    parameter GRES_WIDTH = 10000;
    parameter GRES_START = 10000;

//--------   STARTUP Globals --------------
    wire GSR;
    wire GTS;
    wire GWE;
    wire PRLD;
    wire GRESTORE;
    tri1 p_up_tmp;
    tri (weak1, strong0) PLL_LOCKG = p_up_tmp;

    wire PROGB_GLBL;
    wire CCLKO_GLBL;
    wire FCSBO_GLBL;
    wire [3:0] DO_GLBL;
    wire [3:0] DI_GLBL;
   
    reg GSR_int;
    reg GTS_int;
    reg PRLD_int;
    reg GRESTORE_int;

//--------   JTAG Globals --------------
    wire JTAG_TDO_GLBL;
    wire JTAG_TCK_GLBL;
    wire JTAG_TDI_GLBL;
    wire JTAG_TMS_GLBL;
    wire JTAG_TRST_GLBL;

    reg JTAG_CAPTURE_GLBL;
    reg JTAG_RESET_GLBL;
    reg JTAG_SHIFT_GLBL;
    reg JTAG_UPDATE_GLBL;
    reg JTAG_RUNTEST_GLBL;

    reg JTAG_SEL1_GLBL = 0;
    reg JTAG_SEL2_GLBL = 0 ;
    reg JTAG_SEL3_GLBL = 0;
    reg JTAG_SEL4_GLBL = 0;

    reg JTAG_USER_TDO1_GLBL = 1'bz;
    reg JTAG_USER_TDO2_GLBL = 1'bz;
    reg JTAG_USER_TDO3_GLBL = 1'bz;
    reg JTAG_USER_TDO4_GLBL = 1'bz;

    assign (strong1, weak0) GSR = GSR_int;
    assign (strong1, weak0) GTS = GTS_int;
    assign (weak1, weak0) PRLD = PRLD_int;
    assign (strong1, weak0) GRESTORE = GRESTORE_int;

    initial begin
	GSR_int = 1'b1;
	PRLD_int = 1'b1;
	#(ROC_WIDTH)
	GSR_int = 1'b0;
	PRLD_int = 1'b0;
    end

    initial begin
	GTS_int = 1'b1;
	#(TOC_WIDTH)
	GTS_int = 1'b0;
    end

    initial begin 
	GRESTORE_int = 1'b0;
	#(GRES_START);
	GRESTORE_int = 1'b1;
	#(GRES_WIDTH);
	GRESTORE_int = 1'b0;
    end

endmodule
`endif
