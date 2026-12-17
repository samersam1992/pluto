# Pluto SDR RSSI Monitoring IP - Design Report

## 1. Project Overview
The objective was to add a dedicated Signal Strength Indicator (RSSI) monitoring IP to the Pluto SDR HDL project. The core requirements were:
- Direct collection of I and Q samples from the ADC.
- Averaging filter implementation.
- Result storage in registers (no DDR/DMA usage).
- Configurable sliding average mode.

## 2. IP Core Design: `axi_rssi`
The IP core is designed with two clock domains: a high-speed ADC clock domain for real-time processing and an AXI-Lite clock domain for CPU register access.

### 2.1. Power Calculation
For each valid ADC sample, the instantaneous power $P$ is calculated as:
$$P = I^2 + Q^2$$
The IP uses signed 16-bit multipliers to handle the I and Q samples correctly.

### 2.2. Averaging Filters
The IP supports two modes of averaging, selectable via the `RSSI_CTRL` register:

#### Mode 0: Block Average
In this mode, the IP accumulates power values over a window of $2^N$ samples.
- **Operation**: $\text{Average} = \frac{1}{2^N} \sum_{i=0}^{2^N-1} P_i$
- **Reset**: The accumulator is cleared after each window.

#### Mode 1: Sliding Average (Recursive IIR)
A more responsive, continuous filter that approximates a moving average of $2^N$ points without the memory overhead of a FIFO.
- **Operation**: $acc[n] = acc[n-1] + P[n] - \frac{acc[n-1]}{2^N}$
- **Result**: $\text{RSSI} = \frac{acc[n]}{2^N}$
- **Benefit**: Provides a smooth, continuous output that reacts instantly to signal changes.

## 3. Register Map
The IP is mapped to the AXI address space at `0x7C450000`.

| Offset | Name | Description |
| :--- | :--- | :--- |
| `0x000` | `PCORE_VERSION` | Version Identifier (0x00010001) |
| `0x004` | `ID` | Instance ID |
| `0x008` | `SCRATCH` | R/W Scratchpad for testing |
| `0x010` | `RSSI_CTRL` | Control Register:<br>[0]: Enable<br>[1]: Mode (0: Block, 1: Sliding)<br>[7:4]: N (Window size = $2^N$) |
| `0x014` | `RSSI_VAL`  | Read-only averaged RSSI value |
| `0x018` | `RSSI_STAT` | Status Register:<br>[0]: Window Full (Sliding mode) |

## 4. System Integration
### 4.1. Block Design (BD)
The IP was integrated into `system_bd.tcl` with the following connections:
- **Clock/Reset**: Connected to the AD9361's `l_clk` and `rst`.
- **Data**: Connected to `adc_data_i0` and `adc_data_q0` from the `axi_ad9361` core.
- **AXI**: Connected to the system CPU interconnect.

### 4.2. Build System
The IP was added to the `LIB_DEPS` in the Pluto project `Makefile`, ensuring it is automatically compiled and packaged during the build process.

## 5. Conclusion
The `axi_rssi` IP provides a lightweight, real-time method for monitoring signal power on the Pluto SDR. By avoiding DDR/DMA, it leaves those resources free for high-bandwidth data capture while providing the CPU with instant access to signal strength information.
