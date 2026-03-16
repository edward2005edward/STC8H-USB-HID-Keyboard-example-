#
# SDCC Makefile for mcs51
# ------------------------------------------------------
# PATH
INC_DIR  = -I./src


INCDIR  = ./src
SRCDIR  = ./src
OBJDIR  = ./obj
HEXDIR  = ./hex
LIBDIR  = ./src
LIB_HW  = ./src
TOOLDIR = ./tools

# ------------------------------------------------------
# Target and Source

TARGET = $(HEXDIR)/out




C_SRC := $(wildcard $(SRCDIR)/*.c $(LIBDIR)/*.c $(LIB_HW)/*.c)
ASM_SRC = $(wildcard $(SRCDIR)/*.asm)

C_SRC_FILE = $(notdir $(C_SRC))
C_OBJ_FILE = $(C_SRC_FILE:%.c=%.c.rel)

ASM_SRC_FILE = $(notdir $(ASM_SRC))
ASM_OBJ_FILE = $(ASM_SRC_FILE:%.asm=%.asm.rel)

OBJ = $(addprefix $(OBJDIR)/, $(C_OBJ_FILE)) $(addprefix $(OBJDIR)/, $(ASM_OBJ_FILE)) 

#$(info $(OBJ))

# ------------------------------------------------------
# Usually SDCC's small memory model is the best choice.  If
# you run out of internal RAM, you will need to declare
# variables as "xdata", or switch to larger model

# Memory Model (small, medium, large, huge)
MODEL  = small
# ------------------------------------------------------
# Memory Layout
# PRG Size = 64K Bytes
#CODE_SIZE = --code-loc 0x0000 --code-size 64000
CODE_SIZE = --code-size 64000
# INT-MEM Size = 256 Bytes
#IRAM_SIZE = --idata-loc 0x0000  --iram-size 256
IRAM_SIZE = --iram-size 256
# EXT-MEM Size = 4K Bytes
#XRAM_SIZE = --xram-loc 0x0000 --xram-size 768
XRAM_SIZE = --xram-size 8000

# ------------------------------------------------------
# SDCC

CC = sdcc
AS = sdas8051

MCU_MODEL = mcs51

#LIBS    = 
#LIBPATH = -L $(LIBDIR)

#DEBUG = --debug
AFLAGS =  -l -s 
CFLAGS = $(INC_DIR) -m$(MCU_MODEL) --model-$(MODEL) --out-fmt-ihx --no-xinit-opt $(DEBUG) 
LFLAGS = -m$(MCU_MODEL) --model-$(MODEL) $(CODE_SIZE) $(IRAM_SIZE) $(XRAM_SIZE) --out-fmt-ihx $(DEBUG) 


# ------------------------------------------------------
#S = @

.PHONY: ds

all: $(TARGET).hex

$(HEXDIR)/%.hex: $(OBJDIR)/%.ihx
	@mkdir -p $(@D)  # create directory if it doesn't exist
	$(S) packihx $^ > $@

$(OBJDIR)/%.ihx: $(OBJ)
	@mkdir -p $(@D)  # create directory if it doesn't exist
	$(S) $(CC) -o $@ $(LFLAGS) $^

$(OBJDIR)/%.c.rel: $(LIBDIR)/%.c
	@mkdir -p $(@D)  # create directory if it doesn't exist
	$(S) $(CC) -o $@ $(CFLAGS) -c $^

$(OBJDIR)/%.c.rel: $(LIB_HW)/%.c
	@mkdir -p $(@D)  # create directory if it doesn't exist
	$(S) $(CC) -o $@ $(CFLAGS) -c $^

$(OBJDIR)/%.c.rel: $(SRCDIR)/%.c
	@mkdir -p $(@D)  # create directory if it doesn't exist
	$(S) $(CC) -o $@ $(CFLAGS) -c $^

$(OBJDIR)/%.asm.rel: $(SRCDIR)/%.asm
	@mkdir -p $(@D)  # create directory if it doesn't exist
	$(S) $(AS) $(AFLAGS) -o $@ $^ 


cl:
	$(S) rm -rf $(OBJDIR)/*
	$(S) rm -rf $(TARGET).hex
	$(S) rm -rf $(TARGET).a51
	$(S) rm -rf $(TARGET).bin


bn: 
	makebin -p $(TARGET).hex > $(TARGET).bin

fl:	
	./prog/stc8prog -p /dev/ttyUSB0 -e -f $(TARGET).hex




