ARCHS = arm64 arm64e
TARGET = iphone:clang:latest:15.0
INSTALL_TARGET_PROCESSES = RussianRiderOnline

include $(THEOS)/makefiles/common.mk

TWEAK_NAME = RROImGui

RROImGui_FILES = $(shell find src -path 'src/imgui' -prune -o -path 'src/ImGui' -prune -o \( -name '*.mm' -o -name '*.m' -o -name '*.cpp' \) -print)

RROImGui_FILES += src/imgui/imgui.cpp
RROImGui_FILES += src/imgui/imgui_draw.cpp
RROImGui_FILES += src/imgui/imgui_tables.cpp
RROImGui_FILES += src/imgui/imgui_widgets.cpp
RROImGui_FILES += src/imgui/backends/imgui_impl_metal.mm

RRO_DIAGNOSTIC_NO_PATCH ?= 1

RROImGui_CFLAGS = -DRRO_DIAGNOSTIC_NO_PATCH=$(RRO_DIAGNOSTIC_NO_PATCH) -O2 \
    -Wno-deprecated-declarations \
    -Wno-nullability-completeness \
    -Wno-unused-function \
    -Wno-unused-variable \
    -Isrc \
    -Isrc/ui \
    -Isrc/Includes \
    -Isrc/ImGui \
    -Isrc/imgui \
    -Isrc/imgui/backends \
    -I$(THEOS_PROJECT_DIR)/vendor/dobby/include

RROImGui_OBJCFLAGS = -fobjc-arc
RROImGui_CCFLAGS = -std=c++17 -fexceptions -fpermissive -include $(THEOS_PROJECT_DIR)/src/clang_compat.h

RROImGui_FRAMEWORKS = UIKit Metal MetalKit QuartzCore Foundation AudioToolbox AVFoundation WebKit UserNotifications UniformTypeIdentifiers
RROImGui_LDFLAGS = -lz $(THEOS_PROJECT_DIR)/build/dobby/libdobby.a

include $(THEOS_MAKE_PATH)/tweak.mk
