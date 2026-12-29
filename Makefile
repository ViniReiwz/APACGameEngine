BUILD_DIR = build

.PHONY: all configure build run clean

all: build

configure:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_PREFIX_PATH="$(HOME)/.local"

build: configure
	cmake --build $(BUILD_DIR)

run: build
	./$(BUILD_DIR)/APACGameEngine

clean:
	rm -r $(BUILD_DIR)