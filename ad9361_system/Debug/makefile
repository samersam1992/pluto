#
# This file was created by Xilinx Vitis tool.
#


#
# tools
#

RM = rm -f
RMDIR = rm -rf



#
# variables
#

SDCARD_GEN = sdcard_gen
GENERATE_BIF = ::scw::generate_bif

XPFM_PATH = E:/plutocode/workspace.v.last/pluto/export/pluto/pluto.xpfm
SYS_CONFIG = pluto
DOMAINS = standalone_domain
BIF_PATH = E:/plutocode/workspace.v.last/ad9361_system/Debug/system.bif

BITSTREAM_PATH = E:/plutocode/workspace.v.last/ad9361/_ide/bitstream/system_top.bit
SD_FILES = --elf E:/plutocode/workspace.v.last/ad9361/Debug/ad9361.elf,ps7_cortexa9_0

#
# primary build targets
#

package:
	-@echo Generating bif file for the system project
	generate_system_bif.bat 51222 ${XPFM_PATH} ${DOMAINS} ${BIF_PATH}
	${SDCARD_GEN} --xpfm ${XPFM_PATH} --sys_config ${SYS_CONFIG} --bif ${BIF_PATH} --bitstream ${BITSTREAM_PATH} ${SD_FILES}

clean:
	$(RMDIR) ./_sds
	${RMDIR} package
	${RM} system.bif

.PHONY: all package clean

all: package


