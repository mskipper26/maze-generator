# ==== Project settings ====
CXX      := g++
CXXFLAGS := --std=c++11
SRCS     := main.cpp bmp.cpp
TARGET   := generate_maze

# ==== Default target ====
.PHONY: all
all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

# ==== Debug build (adds symbols, needed for useful valgrind output) ====
.PHONY: debug
debug: CXXFLAGS += -g -O0
debug: clean $(TARGET)

# ==== Run under Valgrind ====
.PHONY: valgrind
valgrind: debug
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)

# ==== Utility targets ====
.PHONY: run clean
run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)