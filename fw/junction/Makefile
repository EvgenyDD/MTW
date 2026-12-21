EXE_NAME=junction
MAKE_BINARY=yes

TCHAIN = arm-none-eabi-
MCPU += -mcpu=cortex-m0 -mthumb
CDIALECT = gnu99
OPT_LVL = 2
DBG_OPTS = -gdwarf-2 -ggdb -g

CFLAGS   += -fvisibility=hidden -funsafe-math-optimizations -fdata-sections -ffunction-sections -fno-move-loop-invariants
CFLAGS   += -fmessage-length=0 -fno-exceptions -fno-common -fno-builtin -ffreestanding
CFLAGS   += -fsingle-precision-constant
CFLAGS   += $(C_FULL_FLAGS)
CFLAGS   += -Werror

CXXFLAGS += -fvisibility=hidden -funsafe-math-optimizations -fdata-sections -ffunction-sections -fno-move-loop-invariants
CXXFLAGS += -fmessage-length=0 -fno-exceptions -fno-common -fno-builtin -ffreestanding
CXXFLAGS += -fvisibility-inlines-hidden -fuse-cxa-atexit -felide-constructors -fno-rtti
CXXFLAGS += -fsingle-precision-constant
CXXFLAGS += $(CXX_FULL_FLAGS)
CXXFLAGS += -Werror

LDFLAGS  += -specs=nano.specs
LDFLAGS  += -Wl,--gc-sections
LDFLAGS  += -Wl,--print-memory-usage

EXT_LIBS +=c m nosys

PPDEFS += USE_STDPERIPH_DRIVER STM32F030

INCDIR += .
INCDIR += CMSIS
INCDIR += STM32F0xx_StdPeriph_Driver/inc

SOURCES += CMSIS/startup_stm32f030x4.S
SOURCES += CMSIS/system_stm32f0xx.c
SOURCES += $(wildcard *.c)
SOURCES += $(wildcard STM32F0xx_StdPeriph_Driver/src/*.c)
SOURCES += $(wildcard display/*.c)
SOURCES += $(wildcard display/fonts/*.c)
SOURCES += $(wildcard display/fonts/num/*.c)
SOURCES += $(wildcard display/fonts/symbols/*.c)

LDSCRIPT += stm32f030f4.ld

include core.mk

#####################
### FLASH & DEBUG ###
#####################

flash: $(BINARY)
	@openocd -d0 -f target/stm32_f0x.cfg -c "program $< 0x08000000 verify reset exit" 

ds:
	@openocd -d0 -f target/stm32_f0x.cfg

debug:
	@set _NO_DEBUG_HEAP=1
	@echo "file $(EXECUTABLE)" > .gdbinit
	@echo "set auto-load safe-path /" >> .gdbinit
	@echo "set confirm off" >> .gdbinit
	@echo "target extended-remote :3333" >> .gdbinit
	@arm-none-eabi-gdb -q -x .gdbinit