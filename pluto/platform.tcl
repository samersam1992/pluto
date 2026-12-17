# 
# Usage: To re-create this platform project launch xsct with below options.
# xsct E:\plutocode\workspace.v.last\pluto\platform.tcl
# 
# OR launch xsct and run below command.
# source E:\plutocode\workspace.v.last\pluto\platform.tcl
# 
# To create the platform in a different location, modify the -out option of "platform create" command.
# -out option specifies the output directory of the platform project.

platform create -name {pluto}\
-hw {E:\plutocode\workspace.v.last\hdl\projects\pluto\system_top.xsa}\
-proc {ps7_cortexa9_0} -os {standalone} -out {E:/plutocode/workspace.v.last}

platform write
platform generate -domains 
platform active {pluto}
platform generate
platform clean
platform generate
platform clean
platform active {pluto}
platform config -updatehw {E:/plutocode/workspace.v.last/hdl/projects/pluto/system_top.xsa}
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform active {pluto}
platform config -updatehw {E:/plutocode/workspace.v.last/hdl/projects/pluto/system_top.xsa}
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
platform clean
platform clean
platform generate
platform clean
platform clean
platform generate
platform clean
platform generate
platform clean
platform clean
platform generate
platform clean
platform clean
platform generate
platform clean
platform generate
platform clean
platform generate
