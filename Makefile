# Compiler and flags
CXX = g++
CXXFLAGS = -fdiagnostics-color=always -g -std=c++17
INCLUDE = -I./include -I"./include/AccountType.h files"

# Directories
SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj

CXXFLAGS += -IC:/OpenSSL-Win64/include
LDFLAGS += -LC:/OpenSSL-Win64/lib -lssl -lcrypto

# Source files
SOURCES = $(SRC_DIR)/main.cpp \
          $(SRC_DIR)/Teller.cpp \
          $(SRC_DIR)/Account.cpp \
          $(SRC_DIR)/Customer.cpp \
          $(SRC_DIR)/DataManager.cpp \
          $(SRC_DIR)/Reports.cpp \
          $(SRC_DIR)/Utils.cpp \
          $(SRC_DIR)/FileManager.cpp \
          $(SRC_DIR)/AccountType/SavingsAccount.cpp \
          $(SRC_DIR)/AccountType/ChequeAccount.cpp \
          $(SRC_DIR)/AccountType/FixedDepositsAccount.cpp \
          $(SRC_DIR)/AccountType/StudentAccount.cpp

# Object files
OBJECTS = $(addprefix $(OBJ_DIR)/,$(notdir $(SOURCES:.cpp=.o)))

# Executable
TARGET = $(BUILD_DIR)/main.exe

# Rules
all: $(TARGET)

$(TARGET): $(OBJECTS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDE) $^ -o $@
	@echo "Build complete: $(TARGET)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDE) -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/AccountType/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDE) -c $< -o $@

# Create directories if they don't exist
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILD_DIR)

# Run the executable
run: $(TARGET)
	@$(TARGET)

.PHONY: all clean run
