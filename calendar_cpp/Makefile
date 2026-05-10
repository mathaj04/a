CXX = g++
CXXFLAGS = -std=c++17 -Wall

SRCS = main.cpp TimeUtils.cpp
OBJS = $(SRCS:.cpp=.o)
EXEC = calendar_app

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(EXEC) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(EXEC)
