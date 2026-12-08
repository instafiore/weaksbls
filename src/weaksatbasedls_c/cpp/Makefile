CC = g++
CFLAGS =  -Wall -Wextra -I. -I/opt/homebrew/include -I $(CONDA_PREFIX)/include $(EXTRA_CFLAGS) --std=c++20  -Wno-macro-redefined -Wno-unused-command-line-argument -Wno-unused-parameter -Wno-missing-field-initializers
LDFLAGS = -L/opt/homebrew/lib -L$(CONDA_PREFIX)/lib -Wl,-rpath,/opt/homebrew/lib -Wl,-rpath,$(CONDA_PREFIX)/lib -lclingo $(EXTRA_LDFLAGS)
BUILD_DIR = build
BIN_DIR = bin
SRC_DIR = src
TARGET = weaksbls
# TARGET = weaksbls-aaai
C = cpp
SRCS = $(shell find $(SRC_DIR) -name '*.$(C)')
ARG_PARSER_CPP = $(shell find $(SRC_DIR)/utils/args-parser  -name '*.cpp')
SRCS_NO_ARGPARSE = $(filter-out $(ARG_PARSER_CPP),$(SRCS))
OBJS = $(addprefix $(BUILD_DIR)/, $(notdir $(SRCS_NO_ARGPARSE:.$(C)=.o)))

BIN_DIR-debug = bin-debug
BUILD_DIR-debug = build-debug
# Default to release mode
BUILD_MODE ?= test
ifeq ($(BUILD_MODE), test)
#     EXTRA_CFLAGS  =  -fsanitize=address -g -O0
#     EXTRA_LDFLAGS = -fsanitize=address
	EXTRA_CFLAGS  =  -g -O0
    EXTRA_LDFLAGS =
	BIN_DIR = $(BIN_DIR-debug)
	BUILD_DIR = $(BUILD_DIR-debug)
else ifeq ($(BUILD_MODE), prof)
    EXTRA_CFLAGS  = -O2 -g -DNDEBUG
    EXTRA_LDFLAGS = -lprofiler -ltcmalloc
	BIN_DIR = bin-prof
	BUILD_DIR = build-prof
else
    EXTRA_CFLAGS  = -O3 -DNDEBUG
    EXTRA_LDFLAGS = 
	BIN_DIR = bin
	BUILD_DIR = build
endif

all: $(TARGET)
	
test:
# 	@echo "SRCS_NO_ARGPARSE: $(SRCS_NO_ARGPARSE)"
	@$(MAKE) BUILD_MODE=test

release:
	@$(MAKE) BUILD_MODE=release

prof:
	@$(MAKE) BUILD_MODE=prof

$(TARGET): $(OBJS)
	
	@mkdir -p $(BIN_DIR)
	$(CC) $^ $(LDFLAGS) -o $(BIN_DIR)/$@

$(BUILD_DIR)/%.o: $(SRC_DIR)/*/%.$(C)
	@mkdir -p $(BUILD_DIR) # Create build directory if not exists
# 	@echo "[make] Compiling $< -> $@"
	$(CC) $(CFLAGS) $(LDFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.$(C)
	@mkdir -p $(BUILD_DIR) # Create build directory if not exists
# 	@echo "[make] Compiling main $< -> $@"
	$(CC) $(CFLAGS) $(LDFLAGS) -c $< -o $@

cleanRelease:
# 	@echo "ARG_PARSER_CPP: $(ARG_PARSER_CPP)"
# 	@echo "SRCS_NO_ARGPARSE: $(SRCS_NO_ARGPARSE)"
# 	@echo "[make] Cleaning up..."
# 	@echo "$(BUILD_DIR) $(BIN_DIR)"
	@rm -rf build bin

cleanProf:
# 	@echo "ARG_PARSER_CPP: $(ARG_PARSER_CPP)"
# 	@echo "SRCS_NO_ARGPARSE: $(SRCS_NO_ARGPARSE)"
# 	@echo "[make] Cleaning up..."
# 	@echo "$(BUILD_DIR) $(BIN_DIR)"
	@rm -rf build-prof bin-prof

clean:
# 	@echo "ARG_PARSER_CPP: $(ARG_PARSER_CPP)"
# 	@echo "SRCS_NO_ARGPARSE: $(SRCS_NO_ARGPARSE)"
# 	@echo "[make] Cleaning up..."
	
	@rm -rf build-debug bin-debug