# ip

source ../../scripts/adi_env.tcl
source $ad_hdl_dir/library/scripts/adi_ip_xilinx.tcl

set src "src"

adi_ip_create axi_rssi
adi_ip_files axi_rssi [list \
  "$src/up_axi.v" \
  "$src/up_xfer_cntrl.v" \
  "$src/up_xfer_data.v" \
  "$src/axi_rssi.v" ]

adi_ip_properties axi_rssi

set_property driver_value 0 [ipx::get_ports -filter "direction==in" -of_objects [ipx::current_core]]

ipx::save_core [ipx::current_core]
