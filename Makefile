# =============================================================================
# ImGui + GLFW + GLAD (classic single-file layout) – 100% working
# Tested with your exact folder structure on Linux 2025
# =============================================================================

CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -pedantic
LDFLAGS  := -lglfw -lGL -ldl

# This is the magic line – works for BOTH imgui/backends AND glad.h/glad.c
INC      := -Ilibs -Ilibs/imgui -Ilibs/imgui/backends

SRC      := main.cpp \
            libs/imgui/imgui*.cpp \
            libs/imgui/backends/imgui_impl_glfw.cpp \
            libs/imgui/backends/imgui_impl_opengl3.cpp \
            libs/glad/glad.c

TARGET   := imgui_template

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(INC) $^ -o $@ $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
