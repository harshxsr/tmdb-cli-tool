CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra
CPPFLAGS = -I$(shell brew --prefix)/include
LDLIBS = -lcurl

TARGET = tmdb-app
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDLIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean