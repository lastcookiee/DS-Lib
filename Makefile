# DS-Lib Makefile
# Custom Data Structure Library Build System

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Wpedantic -I.
DEBUG_FLAGS = -g -DDEBUG -O0
RELEASE_FLAGS = -O2 -DNDEBUG

# Directories
INCLUDE_DIR = include
SRC_DIR = src
BUILD_DIR = build
DOC_DIR = docs

# Source files
MAIN_SOURCE = $(SRC_DIR)/main.cpp
DEMO_TARGET = demo
DEBUG_TARGET = demo_debug

# Header files (for dependency tracking)
HEADERS = $(wildcard $(INCLUDE_DIR)/*.h)

# Default target
.PHONY: all
all: release

# Release build
.PHONY: release
release: CXXFLAGS += $(RELEASE_FLAGS)
release: $(DEMO_TARGET)

# Debug build
.PHONY: debug
debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: $(DEBUG_TARGET)

# Build demo application (release)
$(DEMO_TARGET): $(MAIN_SOURCE) $(HEADERS)
	@echo "Building DS-Lib Demo Application (Release)..."
	@echo "Compiler: $(CXX)"
	@echo "Flags: $(CXXFLAGS)"
	$(CXX) $(CXXFLAGS) -o $(DEMO_TARGET) $(MAIN_SOURCE)
	@echo "Build complete! Run './$(DEMO_TARGET)' to start the demo."

# Build demo application (debug)
$(DEBUG_TARGET): $(MAIN_SOURCE) $(HEADERS)
	@echo "Building DS-Lib Demo Application (Debug)..."
	@echo "Compiler: $(CXX)"
	@echo "Flags: $(CXXFLAGS)"
	$(CXX) $(CXXFLAGS) -o $(DEBUG_TARGET) $(MAIN_SOURCE)
	@echo "Debug build complete! Run './$(DEBUG_TARGET)' to start the demo."

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Test compilation of individual headers
.PHONY: test-headers
test-headers: $(HEADERS)
	@echo "Testing individual header compilation..."
	@for header in $(HEADERS); do \
		echo "Testing $$header..."; \
		echo "#include \"$$header\"" > temp_test.cpp; \
		echo "int main() { return 0; }" >> temp_test.cpp; \
		$(CXX) $(CXXFLAGS) -c temp_test.cpp -o temp_test.o || exit 1; \
		rm -f temp_test.cpp temp_test.o; \
	done
	@echo "All headers compile successfully!"

# Run syntax check without linking
.PHONY: syntax-check
syntax-check: $(MAIN_SOURCE) $(HEADERS)
	@echo "Performing syntax check..."
	$(CXX) $(CXXFLAGS) -fsyntax-only $(MAIN_SOURCE)
	@echo "Syntax check passed!"

# Run the demo application
.PHONY: run
run: $(DEMO_TARGET)
	@echo "Running DS-Lib Demo Application..."
	./$(DEMO_TARGET)

# Run the debug version
.PHONY: run-debug
run-debug: $(DEBUG_TARGET)
	@echo "Running DS-Lib Demo Application (Debug)..."
	./$(DEBUG_TARGET)

# Quick test - compile and run basic operations
.PHONY: quick-test
quick-test: $(DEMO_TARGET)
	@echo "Running quick test (option 4 - Basic Operations)..."
	@echo "4" | ./$(DEMO_TARGET)

# Clean build artifacts
.PHONY: clean
clean:
	@echo "Cleaning build artifacts..."
	rm -f $(DEMO_TARGET) $(DEBUG_TARGET)
	rm -f *.o *.exe
	rm -f temp_test.*
	@echo "Clean complete!"

# Display help information
.PHONY: help
help:
	@echo "DS-Lib Build System"
	@echo "=================="
	@echo ""
	@echo "Available targets:"
	@echo "  all           - Build release version (default)"
	@echo "  release       - Build optimized release version"
	@echo "  debug         - Build debug version with symbols"
	@echo "  test-headers  - Test compilation of individual headers"
	@echo "  syntax-check  - Check syntax without linking"
	@echo "  run           - Build and run the demo application"
	@echo "  run-debug     - Build and run debug version"
	@echo "  quick-test    - Run basic operations test"
	@echo "  clean         - Remove build artifacts"
	@echo "  help          - Show this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make           # Build release version"
	@echo "  make debug     # Build debug version"
	@echo "  make run       # Build and run demo"
	@echo "  make clean     # Clean all build files"

# Additional development targets
.PHONY: check-compiler
check-compiler:
	@echo "Checking compiler information..."
	@echo "Compiler: $(CXX)"
	@$(CXX) --version
	@echo ""
	@echo "C++ Standard Library Info:"
	@echo "#include <iostream>" > temp_check.cpp
	@echo "int main() { std::cout << \"C++ compiler check OK\" << std::endl; return 0; }" >> temp_check.cpp
	@$(CXX) $(CXXFLAGS) temp_check.cpp -o temp_check
	@./temp_check
	@rm -f temp_check.cpp temp_check temp_check.exe

# Performance test build (with optimizations and timing)
.PHONY: performance
performance: CXXFLAGS += $(RELEASE_FLAGS) -DPERFORMANCE_TEST
performance: $(DEMO_TARGET)
	@echo "Performance build complete!"

# Memory debugging build (if valgrind available)
.PHONY: memory-debug
memory-debug: debug
	@echo "Building memory debug version..."
	@echo "Note: Run with 'valgrind ./$(DEBUG_TARGET)' for memory analysis"

# Code style check (basic)
.PHONY: style-check
style-check:
	@echo "Performing basic style check..."
	@echo "Checking for tabs in source files..."
	@! grep -P '\t' $(MAIN_SOURCE) $(HEADERS) || (echo "Found tabs in source files!" && exit 1)
	@echo "Checking for trailing whitespace..."
	@! grep -P ' $$' $(MAIN_SOURCE) $(HEADERS) || (echo "Found trailing whitespace!" && exit 1)
	@echo "Style check passed!"

# Project statistics
.PHONY: stats
stats:
	@echo "DS-Lib Project Statistics"
	@echo "========================"
	@echo "Header files: $(words $(HEADERS))"
	@echo "Source files: 1 (main.cpp)"
	@echo ""
	@echo "Lines of code:"
	@wc -l $(HEADERS) $(MAIN_SOURCE) | tail -n 1
	@echo ""
	@echo "File sizes:"
	@ls -lah $(HEADERS) $(MAIN_SOURCE)

# Install headers (copy to system include directory - requires sudo)
.PHONY: install
install:
	@echo "Installing DS-Lib headers..."
	@echo "This requires sudo privileges to copy headers to /usr/local/include/dslib/"
	sudo mkdir -p /usr/local/include/dslib
	sudo cp $(HEADERS) /usr/local/include/dslib/
	@echo "Installation complete!"
	@echo "Use: #include <dslib/stack.h> in your projects"

# Uninstall headers
.PHONY: uninstall
uninstall:
	@echo "Uninstalling DS-Lib headers..."
	sudo rm -rf /usr/local/include/dslib/
	@echo "Uninstallation complete!"

# Show project structure
.PHONY: tree
tree:
	@echo "DS-Lib Project Structure:"
	@echo "========================"
	@find . -type f -name "*.h" -o -name "*.cpp" -o -name "Makefile" -o -name "README.md" | sort