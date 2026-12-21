CXX = c++
BUILD = build
NATS_PREFIX ?= $(shell brew --prefix cnats 2>/dev/null || echo /usr)
GTEST_PREFIX ?= $(shell brew --prefix googletest 2>/dev/null || echo /usr)
NATS_PORT ?= 4222
NATS_URL ?= nats://127.0.0.1:$(NATS_PORT)

CXXFLAGS = -O2 -std=c++17 -Wall -Wextra -Wpedantic -pthread -Isrc \
           -I$(NATS_PREFIX)/include
LDLIBS = -L$(NATS_PREFIX)/lib -Wl,-rpath,$(NATS_PREFIX)/lib -lnats -pthread
TEST_FLAGS = -I$(GTEST_PREFIX)/include -Itests
TEST_LIBS = -L$(GTEST_PREFIX)/lib -lgtest_main -lgtest -pthread

DOMAIN = $(wildcard src/domain/*.cpp)
USECASES = $(wildcard src/usecases/*.cpp)
ADAPTERS = $(wildcard src/adapters/*.cpp)
HEADERS = $(wildcard src/*/*.hpp tests/*.hpp)
APP = $(DOMAIN) $(USECASES) $(ADAPTERS)
TESTED = $(DOMAIN) $(USECASES) src/adapters/protocol.cpp src/adapters/console.cpp

all: compile_flags.txt $(BUILD)/control $(BUILD)/compute

compile_flags.txt: Makefile
	printf '%s\n' $(CXXFLAGS) $(TEST_FLAGS) > $@

$(BUILD)/control: src/main/control.cpp $(APP) $(HEADERS)
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -o $@ src/main/control.cpp $(APP) $(LDLIBS)

$(BUILD)/compute: src/main/compute.cpp $(APP) $(HEADERS)
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -o $@ src/main/compute.cpp $(APP) $(LDLIBS)

$(BUILD)/tests: $(wildcard tests/*.cpp) $(TESTED) $(HEADERS)
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) $(TEST_FLAGS) -o $@ $(wildcard tests/*.cpp) $(TESTED) $(TEST_LIBS)

test: $(BUILD)/tests
	$(BUILD)/tests

server:
	nats-server -a 127.0.0.1 -p $(NATS_PORT)

server-docker:
	docker run --rm -p 127.0.0.1:$(NATS_PORT):4222 nats:latest

run: all
	$(BUILD)/control $(NATS_URL)

demo: all
	@$(BUILD)/control $(NATS_URL) < example/input.txt

demo-kill: all
	@sh example/kill_demo.sh $(BUILD)/control $(NATS_URL)

clean:
	rm -rf $(BUILD)

.PHONY: all test server server-docker run demo demo-kill clean
