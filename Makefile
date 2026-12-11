CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2
TARGET = lab6

all: $(TARGET)

$(TARGET): main1.cpp
	$(CXX) $(CXXFLAGS) main1.cpp -o $(TARGET)

clean:
	rm -f $(TARGET)