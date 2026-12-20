CXX	=	g++
CXXFLAGS = -Wall -Wextra	-MMD	-MP	-O2	-std=c++20		$(shell pkg-config --cflags sdl3)
LDFLAGS = $(shell pkg-config --libs sdl3)

SRC = src/main.cpp	src/platform/factory.cpp	\
	  src/platform/sdl3/sdl_window.cpp	\
	  src/core/framebuffer.cpp	\
	  src/core/line.cpp	\
	  src/core/objloader.cpp	\
	  src/core/meshrender.cpp	\
	  src/software/softwarerenderer.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = app

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDFLAGS)

%.o:	%.cpp
	$(CXX)	$(CXXFLAGS)	-c	$<	-o	$@

clean:
	rm	-f	$(OBJ)	$(OBJ:.o=.d)	$(TARGET)

.PHONY: clean

-include	$(OBJ:.o=.d)

