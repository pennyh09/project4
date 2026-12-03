#build and run all five GoogleTest executables.
CXX                 = g++
LCOV                = lcov
GENHTML             = genhtml

BIN_DIR             = bin
OBJ_DIR             = obj
INC_DIR             = include
SRC_DIR             = src
TESTS_DIR           = tests
TESTS_SRC_DIR       = $(TESTS_DIR)/src
TESTS_BIN_DIR       = $(TESTS_DIR)/bin
TESTS_OBJ_DIR       = $(TESTS_DIR)/obj
# The handout mentions htmlconv for directory creation and htmlcov for coverage.
TESTS_HTMLCONV_DIR  = $(TESTS_DIR)/htmlconv
TESTS_HTMLCOV_DIR   = $(TESTS_DIR)/htmlcov
COVERAGE_INFO_FILE  = $(TESTS_HTMLCOV_DIR)/lcov.info

CXXFLAGS            = -O0 -std=c++20 -g -Wall -Wextra -fno-inline \
                      --coverage -MMD -MP -I$(INC_DIR) -I$(TESTS_SRC_DIR)
LDFLAGS             = --coverage
# Optimized build for performance measurements.
RELEASE_OBJ_DIR = release/obj
RELEASE_BIN_DIR = release/bin

RELEASE_CXXFLAGS = -O2 -std=c++20 -DNDEBUG -Wall -Wextra \
                   -MMD -MP -I$(INC_DIR) -I$(TESTS_SRC_DIR)
LDLIBS = -lgmock -lgtest -lgtest_main -pthread

ALL_DIRS            = $(BIN_DIR) $(OBJ_DIR) $(TESTS_BIN_DIR) $(TESTS_OBJ_DIR) \
                      $(TESTS_HTMLCONV_DIR) $(TESTS_HTMLCOV_DIR)

GRAPH_OBJECTS       = $(TESTS_OBJ_DIR)/AdjacencyListGraph.o \
                      $(TESTS_OBJ_DIR)/GraphTest.o
MUTABLE_OBJECTS     = $(TESTS_OBJ_DIR)/AdjacencyListGraph.o \
                      $(TESTS_OBJ_DIR)/MutableGraphTest.o
GRID_OBJECTS        = $(TESTS_OBJ_DIR)/MutableGridGraph.o \
                      $(TESTS_OBJ_DIR)/GridGraphTest.o
TRACE_OBJECTS       = $(TESTS_OBJ_DIR)/CircuitTrace.o \
                      $(TESTS_OBJ_DIR)/CircuitTraceTest.o
NET_OBJECTS         = $(TESTS_OBJ_DIR)/CircuitTrace.o \
                      $(TESTS_OBJ_DIR)/CircuitNet.o \
                      $(TESTS_OBJ_DIR)/CircuitNetTest.o
NETLIST_OBJECTS = $(TESTS_OBJ_DIR)/CircuitNetlist.o \
                  $(TESTS_OBJ_DIR)/CircuitNetlistTest.o

CORE_NAMES = AdjacencyListGraph MutableGridGraph \
             CircuitTrace CircuitNet CircuitNetlist \
             CircuitLayer CircuitBoard

CORE_TEST_OBJECTS = $(addprefix $(TESTS_OBJ_DIR)/,$(addsuffix .o,$(CORE_NAMES)))

LAYER_OBJECTS = $(CORE_TEST_OBJECTS) \
                $(TESTS_OBJ_DIR)/CircuitLayerTest.o

BOARD_OBJECTS = $(CORE_TEST_OBJECTS) \
                $(TESTS_OBJ_DIR)/CircuitBoardTest.o

GRAPH_TARGET        = $(TESTS_BIN_DIR)/testgraph
MUTABLE_TARGET      = $(TESTS_BIN_DIR)/testmutablegraph
GRID_TARGET         = $(TESTS_BIN_DIR)/testgridgraph
TRACE_TARGET        = $(TESTS_BIN_DIR)/testtrace
NET_TARGET          = $(TESTS_BIN_DIR)/testnet
NETLIST_TARGET      = $(TESTS_BIN_DIR)/testnetlist
LAYER_TARGET        = $(TESTS_BIN_DIR)/testlayer
BOARD_TARGET        = $(TESTS_BIN_DIR)/testboard

ALL_TEST_TARGETS    = $(GRAPH_TARGET) $(MUTABLE_TARGET) \
                      $(GRID_TARGET) $(TRACE_TARGET) \
                      $(NET_TARGET) $(NETLIST_TARGET) \
                      $(LAYER_TARGET) $(BOARD_TARGET)

.PHONY: all directories make_directories test testgraph testmutablegraph \
        testgrid testgridgraph testtrace testnet run_testgraph \
        run_testmutablegraph run_testgridgraph run_testtrace run_testnet \
        coverage generate_coverage clean

all: directories test coverage apps

directories: $(ALL_DIRS)
make_directories: directories

$(ALL_DIRS):
	mkdir -p $@

# Put instrumented object files under tests/obj so gcov/lcov can find them.
$(TESTS_OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(TESTS_OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TESTS_OBJ_DIR)/%.o: $(TESTS_SRC_DIR)/%.cpp | $(TESTS_OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Optional non-test object rule in obj/ for use by later build targets.
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(GRAPH_TARGET): $(GRAPH_OBJECTS) | $(TESTS_BIN_DIR)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(MUTABLE_TARGET): $(MUTABLE_OBJECTS) | $(TESTS_BIN_DIR)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(GRID_TARGET): $(GRID_OBJECTS) | $(TESTS_BIN_DIR)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(TRACE_TARGET): $(TRACE_OBJECTS) | $(TESTS_BIN_DIR)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(NET_TARGET): $(NET_OBJECTS) | $(TESTS_BIN_DIR)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

# All five executables are built before any tests run.
test: $(ALL_TEST_TARGETS)
	@set -e; for executable in $(ALL_TEST_TARGETS); do ./$$executable; done

testgraph run_testgraph: $(GRAPH_TARGET)
	./$(GRAPH_TARGET)

testmutablegraph run_testmutablegraph: $(MUTABLE_TARGET)
	./$(MUTABLE_TARGET)

testgrid testgridgraph run_testgridgraph: $(GRID_TARGET)
	./$(GRID_TARGET)

testtrace run_testtrace: $(TRACE_TARGET)
	./$(TRACE_TARGET)

testnet run_testnet: $(NET_TARGET)
	./$(NET_TARGET)

# Run the tests first so the coverage counters have data to process.
coverage generate_coverage: test | $(TESTS_HTMLCOV_DIR)
	@$(LCOV) --capture --directory `pwd` \
		--output-file $(COVERAGE_INFO_FILE) \
		--ignore-errors inconsistent,source 2> lcov.err; \
		status=$$?; grep -v 'mismatched end line' lcov.err >&2 || true; \
		rm -f lcov.err; exit $$status
	lcov --remove $(COVERAGE_INFO_FILE) '/usr/*' '*/tests/src/*' \
    --ignore-errors inconsistent \
    --output-file $(COVERAGE_INFO_FILE)
	$(GENHTML) $(COVERAGE_INFO_FILE) --output-directory $(TESTS_HTMLCOV_DIR)

clean:
	rm -rf $(BIN_DIR) $(OBJ_DIR) $(TESTS_HTMLCONV_DIR) \
	       $(TESTS_HTMLCOV_DIR) $(TESTS_BIN_DIR) $(TESTS_OBJ_DIR)

# Header dependencies generated by -MMD -MP.
-include $(wildcard $(TESTS_OBJ_DIR)/*.d) $(wildcard $(OBJ_DIR)/*.d)

.PHONY: testnetlist testlayer testboard

$(NETLIST_TARGET): $(NETLIST_OBJECTS) | $(TESTS_BIN_DIR)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(LAYER_TARGET): $(LAYER_OBJECTS) | $(TESTS_BIN_DIR)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BOARD_TARGET): $(BOARD_OBJECTS) | $(TESTS_BIN_DIR)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

testnetlist: $(NETLIST_TARGET)
	./$(NETLIST_TARGET)

testlayer: $(LAYER_TARGET)
	./$(LAYER_TARGET)

testboard: $(BOARD_TARGET)
	./$(BOARD_TARGET)

APP_NAMES = verifyboard routenetlist renderboard
APP_TARGETS = $(addprefix $(BIN_DIR)/,$(APP_NAMES))

CORE_OBJECTS = $(addprefix $(OBJ_DIR)/,$(addsuffix .o,$(CORE_NAMES)))
APP_OBJECTS = $(CORE_OBJECTS) $(OBJ_DIR)/CircuitUtils.o

.PHONY: apps

apps: $(APP_TARGETS)

$(APP_TARGETS): $(BIN_DIR)/%: $(OBJ_DIR)/%.o $(APP_OBJECTS) | $(BIN_DIR)
	$(CXX) $(LDFLAGS) $^ -pthread -o $@

# Separate optimized objects and executables.
RELEASE_CORE_OBJECTS = $(addprefix $(RELEASE_OBJ_DIR)/,$(addsuffix .o,$(CORE_NAMES)))
RELEASE_APP_OBJECTS = $(RELEASE_CORE_OBJECTS) $(RELEASE_OBJ_DIR)/CircuitUtils.o
RELEASE_APP_TARGETS = $(addprefix $(RELEASE_BIN_DIR)/,$(APP_NAMES))

.PHONY: release

release: $(RELEASE_APP_TARGETS)

$(RELEASE_OBJ_DIR) $(RELEASE_BIN_DIR):
	mkdir -p $@

$(RELEASE_OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(RELEASE_OBJ_DIR)
	$(CXX) $(RELEASE_CXXFLAGS) -c $< -o $@

$(RELEASE_APP_TARGETS): $(RELEASE_BIN_DIR)/%: $(RELEASE_OBJ_DIR)/%.o $(RELEASE_APP_OBJECTS) | $(RELEASE_BIN_DIR)
	$(CXX) $^ -pthread -o $@

-include $(wildcard $(RELEASE_OBJ_DIR)/*.d)