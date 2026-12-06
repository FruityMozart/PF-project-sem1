CXX = g++
CXXFLAGS = -std=c++17 -I/usr/local/include
LDFLAGS = -L/usr/local/lib -Wl,-rpath,/usr/local/lib
LIBS = -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system

TARGET = build/game

.PHONY: all run clean

all: $(TARGET)

$(TARGET): s.cpp movement.h
	mkdir -p build
	$(CXX) s.cpp -o $(TARGET) $(CXXFLAGS) $(LDFLAGS) $(LIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build
