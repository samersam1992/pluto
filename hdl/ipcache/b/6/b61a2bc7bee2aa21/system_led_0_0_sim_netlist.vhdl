-- Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
-- --------------------------------------------------------------------------------
-- Tool Version: Vivado v.2022.2 (lin64) Build 3671981 Fri Oct 14 04:59:54 MDT 2022
-- Date        : Mon Jul 15 03:44:53 2024
-- Host        : user-B365-HD3 running 64-bit Ubuntu 20.04.6 LTS
-- Command     : write_vhdl -force -mode funcsim -rename_top decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix -prefix
--               decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix_ system_led_0_0_sim_netlist.vhdl
-- Design      : system_led_0_0
-- Purpose     : This VHDL netlist is a functional simulation representation of the design and should not be modified or
--               synthesized. This netlist cannot be used for SDF annotated simulation.
-- Device      : xc7z010clg225-1
-- --------------------------------------------------------------------------------
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
library UNISIM;
use UNISIM.VCOMPONENTS.ALL;
entity decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix_led is
  port (
    BLINK : out STD_LOGIC;
    CLK : in STD_LOGIC
  );
end decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix_led;

architecture STRUCTURE of decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix_led is
  signal \^blink\ : STD_LOGIC;
  signal BLINK_0 : STD_LOGIC;
  signal BLINK_i_1_n_0 : STD_LOGIC;
  signal p_1_in : STD_LOGIC_VECTOR ( 31 downto 0 );
  signal rCnt : STD_LOGIC_VECTOR ( 31 downto 0 );
  signal \rCnt0_carry__0_n_0\ : STD_LOGIC;
  signal \rCnt0_carry__0_n_1\ : STD_LOGIC;
  signal \rCnt0_carry__0_n_2\ : STD_LOGIC;
  signal \rCnt0_carry__0_n_3\ : STD_LOGIC;
  signal \rCnt0_carry__1_n_0\ : STD_LOGIC;
  signal \rCnt0_carry__1_n_1\ : STD_LOGIC;
  signal \rCnt0_carry__1_n_2\ : STD_LOGIC;
  signal \rCnt0_carry__1_n_3\ : STD_LOGIC;
  signal \rCnt0_carry__2_n_0\ : STD_LOGIC;
  signal \rCnt0_carry__2_n_1\ : STD_LOGIC;
  signal \rCnt0_carry__2_n_2\ : STD_LOGIC;
  signal \rCnt0_carry__2_n_3\ : STD_LOGIC;
  signal \rCnt0_carry__3_n_0\ : STD_LOGIC;
  signal \rCnt0_carry__3_n_1\ : STD_LOGIC;
  signal \rCnt0_carry__3_n_2\ : STD_LOGIC;
  signal \rCnt0_carry__3_n_3\ : STD_LOGIC;
  signal \rCnt0_carry__4_n_0\ : STD_LOGIC;
  signal \rCnt0_carry__4_n_1\ : STD_LOGIC;
  signal \rCnt0_carry__4_n_2\ : STD_LOGIC;
  signal \rCnt0_carry__4_n_3\ : STD_LOGIC;
  signal \rCnt0_carry__5_n_0\ : STD_LOGIC;
  signal \rCnt0_carry__5_n_1\ : STD_LOGIC;
  signal \rCnt0_carry__5_n_2\ : STD_LOGIC;
  signal \rCnt0_carry__5_n_3\ : STD_LOGIC;
  signal \rCnt0_carry__6_n_2\ : STD_LOGIC;
  signal \rCnt0_carry__6_n_3\ : STD_LOGIC;
  signal rCnt0_carry_n_0 : STD_LOGIC;
  signal rCnt0_carry_n_1 : STD_LOGIC;
  signal rCnt0_carry_n_2 : STD_LOGIC;
  signal rCnt0_carry_n_3 : STD_LOGIC;
  signal \rCnt[31]_i_2_n_0\ : STD_LOGIC;
  signal \rCnt[31]_i_3_n_0\ : STD_LOGIC;
  signal \rCnt[31]_i_4_n_0\ : STD_LOGIC;
  signal \rCnt[31]_i_5_n_0\ : STD_LOGIC;
  signal \rCnt[31]_i_6_n_0\ : STD_LOGIC;
  signal \rCnt[31]_i_7_n_0\ : STD_LOGIC;
  signal \NLW_rCnt0_carry__6_CO_UNCONNECTED\ : STD_LOGIC_VECTOR ( 3 downto 2 );
  signal \NLW_rCnt0_carry__6_O_UNCONNECTED\ : STD_LOGIC_VECTOR ( 3 to 3 );
  attribute ADDER_THRESHOLD : integer;
  attribute ADDER_THRESHOLD of rCnt0_carry : label is 35;
  attribute ADDER_THRESHOLD of \rCnt0_carry__0\ : label is 35;
  attribute ADDER_THRESHOLD of \rCnt0_carry__1\ : label is 35;
  attribute ADDER_THRESHOLD of \rCnt0_carry__2\ : label is 35;
  attribute ADDER_THRESHOLD of \rCnt0_carry__3\ : label is 35;
  attribute ADDER_THRESHOLD of \rCnt0_carry__4\ : label is 35;
  attribute ADDER_THRESHOLD of \rCnt0_carry__5\ : label is 35;
  attribute ADDER_THRESHOLD of \rCnt0_carry__6\ : label is 35;
  attribute SOFT_HLUTNM : string;
  attribute SOFT_HLUTNM of \rCnt[0]_i_1\ : label is "soft_lutpair0";
  attribute SOFT_HLUTNM of \rCnt[31]_i_2\ : label is "soft_lutpair0";
begin
  BLINK <= \^blink\;
BLINK_i_1: unisim.vcomponents.LUT2
    generic map(
      INIT => X"6"
    )
        port map (
      I0 => BLINK_0,
      I1 => \^blink\,
      O => BLINK_i_1_n_0
    );
BLINK_reg: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => BLINK_i_1_n_0,
      Q => \^blink\,
      R => '0'
    );
rCnt0_carry: unisim.vcomponents.CARRY4
     port map (
      CI => '0',
      CO(3) => rCnt0_carry_n_0,
      CO(2) => rCnt0_carry_n_1,
      CO(1) => rCnt0_carry_n_2,
      CO(0) => rCnt0_carry_n_3,
      CYINIT => rCnt(0),
      DI(3 downto 0) => B"0000",
      O(3 downto 0) => p_1_in(4 downto 1),
      S(3 downto 0) => rCnt(4 downto 1)
    );
\rCnt0_carry__0\: unisim.vcomponents.CARRY4
     port map (
      CI => rCnt0_carry_n_0,
      CO(3) => \rCnt0_carry__0_n_0\,
      CO(2) => \rCnt0_carry__0_n_1\,
      CO(1) => \rCnt0_carry__0_n_2\,
      CO(0) => \rCnt0_carry__0_n_3\,
      CYINIT => '0',
      DI(3 downto 0) => B"0000",
      O(3 downto 0) => p_1_in(8 downto 5),
      S(3 downto 0) => rCnt(8 downto 5)
    );
\rCnt0_carry__1\: unisim.vcomponents.CARRY4
     port map (
      CI => \rCnt0_carry__0_n_0\,
      CO(3) => \rCnt0_carry__1_n_0\,
      CO(2) => \rCnt0_carry__1_n_1\,
      CO(1) => \rCnt0_carry__1_n_2\,
      CO(0) => \rCnt0_carry__1_n_3\,
      CYINIT => '0',
      DI(3 downto 0) => B"0000",
      O(3 downto 0) => p_1_in(12 downto 9),
      S(3 downto 0) => rCnt(12 downto 9)
    );
\rCnt0_carry__2\: unisim.vcomponents.CARRY4
     port map (
      CI => \rCnt0_carry__1_n_0\,
      CO(3) => \rCnt0_carry__2_n_0\,
      CO(2) => \rCnt0_carry__2_n_1\,
      CO(1) => \rCnt0_carry__2_n_2\,
      CO(0) => \rCnt0_carry__2_n_3\,
      CYINIT => '0',
      DI(3 downto 0) => B"0000",
      O(3 downto 0) => p_1_in(16 downto 13),
      S(3 downto 0) => rCnt(16 downto 13)
    );
\rCnt0_carry__3\: unisim.vcomponents.CARRY4
     port map (
      CI => \rCnt0_carry__2_n_0\,
      CO(3) => \rCnt0_carry__3_n_0\,
      CO(2) => \rCnt0_carry__3_n_1\,
      CO(1) => \rCnt0_carry__3_n_2\,
      CO(0) => \rCnt0_carry__3_n_3\,
      CYINIT => '0',
      DI(3 downto 0) => B"0000",
      O(3 downto 0) => p_1_in(20 downto 17),
      S(3 downto 0) => rCnt(20 downto 17)
    );
\rCnt0_carry__4\: unisim.vcomponents.CARRY4
     port map (
      CI => \rCnt0_carry__3_n_0\,
      CO(3) => \rCnt0_carry__4_n_0\,
      CO(2) => \rCnt0_carry__4_n_1\,
      CO(1) => \rCnt0_carry__4_n_2\,
      CO(0) => \rCnt0_carry__4_n_3\,
      CYINIT => '0',
      DI(3 downto 0) => B"0000",
      O(3 downto 0) => p_1_in(24 downto 21),
      S(3 downto 0) => rCnt(24 downto 21)
    );
\rCnt0_carry__5\: unisim.vcomponents.CARRY4
     port map (
      CI => \rCnt0_carry__4_n_0\,
      CO(3) => \rCnt0_carry__5_n_0\,
      CO(2) => \rCnt0_carry__5_n_1\,
      CO(1) => \rCnt0_carry__5_n_2\,
      CO(0) => \rCnt0_carry__5_n_3\,
      CYINIT => '0',
      DI(3 downto 0) => B"0000",
      O(3 downto 0) => p_1_in(28 downto 25),
      S(3 downto 0) => rCnt(28 downto 25)
    );
\rCnt0_carry__6\: unisim.vcomponents.CARRY4
     port map (
      CI => \rCnt0_carry__5_n_0\,
      CO(3 downto 2) => \NLW_rCnt0_carry__6_CO_UNCONNECTED\(3 downto 2),
      CO(1) => \rCnt0_carry__6_n_2\,
      CO(0) => \rCnt0_carry__6_n_3\,
      CYINIT => '0',
      DI(3 downto 0) => B"0000",
      O(3) => \NLW_rCnt0_carry__6_O_UNCONNECTED\(3),
      O(2 downto 0) => p_1_in(31 downto 29),
      S(3) => '0',
      S(2 downto 0) => rCnt(31 downto 29)
    );
\rCnt[0]_i_1\: unisim.vcomponents.LUT1
    generic map(
      INIT => X"1"
    )
        port map (
      I0 => rCnt(0),
      O => p_1_in(0)
    );
\rCnt[31]_i_1\: unisim.vcomponents.LUT6
    generic map(
      INIT => X"8000000000000000"
    )
        port map (
      I0 => \rCnt[31]_i_2_n_0\,
      I1 => \rCnt[31]_i_3_n_0\,
      I2 => \rCnt[31]_i_4_n_0\,
      I3 => \rCnt[31]_i_5_n_0\,
      I4 => \rCnt[31]_i_6_n_0\,
      I5 => \rCnt[31]_i_7_n_0\,
      O => BLINK_0
    );
\rCnt[31]_i_2\: unisim.vcomponents.LUT2
    generic map(
      INIT => X"1"
    )
        port map (
      I0 => rCnt(0),
      I1 => rCnt(1),
      O => \rCnt[31]_i_2_n_0\
    );
\rCnt[31]_i_3\: unisim.vcomponents.LUT6
    generic map(
      INIT => X"0000000000000001"
    )
        port map (
      I0 => rCnt(4),
      I1 => rCnt(5),
      I2 => rCnt(2),
      I3 => rCnt(3),
      I4 => rCnt(7),
      I5 => rCnt(6),
      O => \rCnt[31]_i_3_n_0\
    );
\rCnt[31]_i_4\: unisim.vcomponents.LUT6
    generic map(
      INIT => X"0000000000000001"
    )
        port map (
      I0 => rCnt(10),
      I1 => rCnt(11),
      I2 => rCnt(8),
      I3 => rCnt(9),
      I4 => rCnt(13),
      I5 => rCnt(12),
      O => \rCnt[31]_i_4_n_0\
    );
\rCnt[31]_i_5\: unisim.vcomponents.LUT6
    generic map(
      INIT => X"0000000000000001"
    )
        port map (
      I0 => rCnt(16),
      I1 => rCnt(17),
      I2 => rCnt(14),
      I3 => rCnt(15),
      I4 => rCnt(19),
      I5 => rCnt(18),
      O => \rCnt[31]_i_5_n_0\
    );
\rCnt[31]_i_6\: unisim.vcomponents.LUT6
    generic map(
      INIT => X"0000000100000000"
    )
        port map (
      I0 => rCnt(22),
      I1 => rCnt(23),
      I2 => rCnt(20),
      I3 => rCnt(21),
      I4 => rCnt(25),
      I5 => rCnt(24),
      O => \rCnt[31]_i_6_n_0\
    );
\rCnt[31]_i_7\: unisim.vcomponents.LUT6
    generic map(
      INIT => X"0000000000000001"
    )
        port map (
      I0 => rCnt(28),
      I1 => rCnt(29),
      I2 => rCnt(26),
      I3 => rCnt(27),
      I4 => rCnt(31),
      I5 => rCnt(30),
      O => \rCnt[31]_i_7_n_0\
    );
\rCnt_reg[0]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(0),
      Q => rCnt(0),
      R => BLINK_0
    );
\rCnt_reg[10]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(10),
      Q => rCnt(10),
      R => BLINK_0
    );
\rCnt_reg[11]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(11),
      Q => rCnt(11),
      R => BLINK_0
    );
\rCnt_reg[12]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(12),
      Q => rCnt(12),
      R => BLINK_0
    );
\rCnt_reg[13]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(13),
      Q => rCnt(13),
      R => BLINK_0
    );
\rCnt_reg[14]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(14),
      Q => rCnt(14),
      R => BLINK_0
    );
\rCnt_reg[15]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(15),
      Q => rCnt(15),
      R => BLINK_0
    );
\rCnt_reg[16]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(16),
      Q => rCnt(16),
      R => BLINK_0
    );
\rCnt_reg[17]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(17),
      Q => rCnt(17),
      R => BLINK_0
    );
\rCnt_reg[18]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(18),
      Q => rCnt(18),
      R => BLINK_0
    );
\rCnt_reg[19]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(19),
      Q => rCnt(19),
      R => BLINK_0
    );
\rCnt_reg[1]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(1),
      Q => rCnt(1),
      R => BLINK_0
    );
\rCnt_reg[20]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(20),
      Q => rCnt(20),
      R => BLINK_0
    );
\rCnt_reg[21]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(21),
      Q => rCnt(21),
      R => BLINK_0
    );
\rCnt_reg[22]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(22),
      Q => rCnt(22),
      R => BLINK_0
    );
\rCnt_reg[23]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(23),
      Q => rCnt(23),
      R => BLINK_0
    );
\rCnt_reg[24]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(24),
      Q => rCnt(24),
      R => BLINK_0
    );
\rCnt_reg[25]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(25),
      Q => rCnt(25),
      R => BLINK_0
    );
\rCnt_reg[26]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(26),
      Q => rCnt(26),
      R => BLINK_0
    );
\rCnt_reg[27]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(27),
      Q => rCnt(27),
      R => BLINK_0
    );
\rCnt_reg[28]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(28),
      Q => rCnt(28),
      R => BLINK_0
    );
\rCnt_reg[29]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(29),
      Q => rCnt(29),
      R => BLINK_0
    );
\rCnt_reg[2]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(2),
      Q => rCnt(2),
      R => BLINK_0
    );
\rCnt_reg[30]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(30),
      Q => rCnt(30),
      R => BLINK_0
    );
\rCnt_reg[31]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(31),
      Q => rCnt(31),
      R => BLINK_0
    );
\rCnt_reg[3]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(3),
      Q => rCnt(3),
      R => BLINK_0
    );
\rCnt_reg[4]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(4),
      Q => rCnt(4),
      R => BLINK_0
    );
\rCnt_reg[5]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(5),
      Q => rCnt(5),
      R => BLINK_0
    );
\rCnt_reg[6]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(6),
      Q => rCnt(6),
      R => BLINK_0
    );
\rCnt_reg[7]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(7),
      Q => rCnt(7),
      R => BLINK_0
    );
\rCnt_reg[8]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(8),
      Q => rCnt(8),
      R => BLINK_0
    );
\rCnt_reg[9]\: unisim.vcomponents.FDRE
    generic map(
      INIT => '0'
    )
        port map (
      C => CLK,
      CE => '1',
      D => p_1_in(9),
      Q => rCnt(9),
      R => BLINK_0
    );
end STRUCTURE;
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
library UNISIM;
use UNISIM.VCOMPONENTS.ALL;
entity decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix is
  port (
    CLK : in STD_LOGIC;
    BLINK : out STD_LOGIC
  );
  attribute NotValidForBitStream : boolean;
  attribute NotValidForBitStream of decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix : entity is true;
  attribute CHECK_LICENSE_TYPE : string;
  attribute CHECK_LICENSE_TYPE of decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix : entity is "system_led_0_0,led,{}";
  attribute DowngradeIPIdentifiedWarnings : string;
  attribute DowngradeIPIdentifiedWarnings of decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix : entity is "yes";
  attribute IP_DEFINITION_SOURCE : string;
  attribute IP_DEFINITION_SOURCE of decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix : entity is "module_ref";
  attribute X_CORE_INFO : string;
  attribute X_CORE_INFO of decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix : entity is "led,Vivado 2022.2";
end decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix;

architecture STRUCTURE of decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix is
  attribute X_INTERFACE_INFO : string;
  attribute X_INTERFACE_INFO of CLK : signal is "xilinx.com:signal:clock:1.0 CLK CLK";
  attribute X_INTERFACE_PARAMETER : string;
  attribute X_INTERFACE_PARAMETER of CLK : signal is "XIL_INTERFACENAME CLK, FREQ_HZ 100000000, FREQ_TOLERANCE_HZ 0, PHASE 0.0, CLK_DOMAIN system_sys_ps7_0_FCLK_CLK0, INSERT_VIP 0";
begin
inst: entity work.decalper_eb_ot_sdeen_pot_pi_dehcac_xnilix_led
     port map (
      BLINK => BLINK,
      CLK => CLK
    );
end STRUCTURE;
