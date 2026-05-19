
CXX = g++


CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc


BUILD_DIR = build


TARGET = $(BUILD_DIR)/search_engine


SRCS = $(wildcard *.cpp) $(wildcard src/*.cpp)

OBJS = $(patsubst %.cpp, $(BUILD_DIR)/%.o, $(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)
