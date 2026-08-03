BUILD := build
OUT := $(BUILD)/out

CXX := x86_64-w64-mingw32-g++
CC := x86_64-w64-mingw32-gcc
AR := x86_64-w64-mingw32-ar
CXXFLAGS := -Wall -g -fpermissive
CFLAGS := -Wall -g

MODULES := Actions Commands GUI Grid GameObjects Players CMUgraphicsLib
APP_DIR := Application

INCLUDES := -I. $(foreach m,$(MODULES),-I$(m)/inc) -I$(APP_DIR)/inc -ICMUgraphicsLib/jpeg/inc -IActions/PlayerActions/inc -IActions/DesignerActions/inc
CXXFLAGS += $(INCLUDES)
CFLAGS += $(INCLUDES)

LDFLAGS := -L$(OUT) -static-libgcc -static-libstdc++ -static
LDLIBS := -lgdi32 -luser32 -lcomdlg32 -lwinmm

.PHONY: all clean run

all: $(OUT)/App.exe

define MODULE_RULES
$(1)_SRCS := $$(wildcard $(1)/src/*.cpp $(1)/src/*.c $(1)/*/src/*.cpp $(1)/*/src/*.c)
$(1)_OBJS := $$(patsubst $(1)/%,$(BUILD)/$(1)/%.o,$$(basename $$($(1)_SRCS)))

$(BUILD)/$(1)/%.o: $(1)/%.cpp
	@mkdir -p $$(dir $$@)
	$$(CXX) $$(CXXFLAGS) -c $$< -o $$@

$(BUILD)/$(1)/%.o: $(1)/%.c
	@mkdir -p $$(dir $$@)
	$$(CC) $$(CFLAGS) -c $$< -o $$@

$(OUT)/lib$(1).a: $$($(1)_OBJS)
	@mkdir -p $(OUT)
	$$(AR) rcs $$@ $$^
endef

$(foreach m,$(MODULES),$(eval $(call MODULE_RULES,$(m))))

APP_SRCS := $(wildcard $(APP_DIR)/src/*.cpp)
APP_OBJS := $(patsubst $(APP_DIR)/%.cpp,$(BUILD)/$(APP_DIR)/%.o,$(APP_SRCS))

$(BUILD)/$(APP_DIR)/%.o: $(APP_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

MODULE_LIBS := $(foreach m,$(MODULES),$(OUT)/lib$(m).a)

$(OUT)/App.exe: $(APP_OBJS) $(MODULE_LIBS)
	$(CXX) $(APP_OBJS) -o $@ $(LDFLAGS) -Wl,--start-group $(foreach m,$(MODULES),-l$(m)) -Wl,--end-group $(LDLIBS)

run: all
	./$(OUT)/App.exe

clean:
	rm -rf $(BUILD)
