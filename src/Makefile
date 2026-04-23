# $Id $

# Makefile for Interface Red. Works fine on my Debian system.
# You may need to use 'gmake' on BSD systems.

COLOR = \033[36m
NOCOLOR = \033[0m
CC = gcc
RM = rm
EXE = ir
PROJECT := $(shell echo $(EXE) | tr A-Z a-z)
# the mandatory modules to be installed
MODULES := stats roles skills editor

C_FLAGS = -Wall -pedantic -Wno-char-subscripts -Wno-unused-variable \
	  -Wno-pointer-sign -Wno-format-truncation -Wno-format-overflow \
	  -Wno-maybe-uninitialized
#C_FLAGS = -Wall
L_FLAGS = -lm -lz -lpthread -lcrypt

# Source Files
SRC_FILES := $(wildcard *.c)

# include each module
include $(patsubst %,%/module.mk, $(MODULES))

# Object Files
OBJ_DIR = obj
OBJ_FILES := $(patsubst %.c,$(OBJ_DIR)/%.o,$(SRC_FILES))

BACKUP_DIRS := ../interface-red
BACKUP_FILE := backup/$(PROJECT)-$(shell date +%Y-%m-%d).tar.gz

all: $(OBJ_FILES)
	@$(CC) -o $(EXE) $(OBJ_FILES) $(L_FLAGS)
	@echo  "$(COLOR)$(EXE) successfully compiled."\
		  "To run the mud, use ./$(EXE) [port] $(NOCOLOR)\n"\

$(OBJ_DIR)/%.o: %.c
	@echo "Compiling $<"
	@$(CC) -c $(C_FLAGS) -o $@ $<

backup:	clean
	@echo "Backing up: $(BACKUP_DIRS)"
	@(cd ..; tar -zcf $(BACKUP_FILE) $(BACKUP_DIRS))
	@echo  "$(COLOR)New backup created: $(BACKUP_FILE)$(NOCOLOR)"

clean:
	@rm -f $(EXE)
	@rm -f $(OBJ_FILES) *~ *.bak *.orig *.rej
	@echo "Interface Red source files cleaned"
