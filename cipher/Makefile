CXX = g++
CXXFLAGS = -Wall -O2
LIBS = -lcryptopp
TARGET = cipher
SRC = cipher.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET) *.o

.PHONY: all clean
