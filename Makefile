CXX = g++

CXXFLAGS = -g \
	-Iinclude \
	-Iinclude/CORE \
	-Iinclude/Screens \
	-Iinclude/Utilities/MyLibrary \
	-Wall \
	-std=c++17 \
	-Wno-unknown-pragmas \
	-MMD -MP

# Compile all utility sources recursively,
# but exclude the library demo entry point.
LIB_SRCS = $(filter-out include/Utilities/MyLibrary/MyLib.cpp, \
	$(shell find include/Utilities/MyLibrary -type f -name '*.cpp' | sort))

SRCS = src/main.cpp $(LIB_SRCS)

OBJS = $(SRCS:.cpp=.o)

DEPS = $(OBJS:.o=.d)

TARGET = BankSystem.out


all: $(TARGET)


$(TARGET): $(OBJS)
	$(CXX) -o $@ $^


%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@


# Include automatically generated header dependencies.
-include $(DEPS)


clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)
