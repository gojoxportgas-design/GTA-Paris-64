BUILD_DIR = build
ROM_TITLE = GTA PARIS 64
ROM_VERSION = 0.1

SOURCE_DIR = src
SOURCES = $(wildcard $(SOURCE_DIR)/*.c)

include $(N64_INST)/include/n64.mk

.PHONY: all clean
all: $(BUILD_DIR)/gta_paris_64.z64

clean:
	rm -rf $(BUILD_DIR)
