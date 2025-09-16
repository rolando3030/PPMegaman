# ---- Paths de includes
SPDLOG_INC  = external/spdlog/include
JSON_INC    = external/nlohmann_json/single_include
SDL3_INC    = external/SDL3/include
SDLIMG_INC  = external/SDL3_Image/include

# ---- Paths de libs (Windows MinGW)
SDL3_LIB    = external/SDL3/lib
SDLIMG_LIB  = external/SDL3_Image/lib

# ---- Flags
CXXFLAGS   += -std=c++20 -O2 -Wall -Wextra -I$(SPDLOG_INC) -I$(JSON_INC) -I$(SDL3_INC) -I$(SDLIMG_INC)
LDFLAGS    += -L$(SDL3_LIB) -L$(SDLIMG_LIB)
LDLIBS     += -lSDL3 -lSDL3_image -lwinmm -limm32 -lversion -lole32 -loleaut32 -lsetupapi -lshell32 -luser32 -lgdi32 -luuid

all: build_main build_file_management link

build_main:
	g++ -c ./src/main.cpp $(CXXFLAGS) -o ./bin/main.o

build_file_management:
	g++ -c ./src/file_management.cpp $(CXXFLAGS) -o ./bin/file_management.o

link: ./bin/file_management.o ./bin/main.o
	g++ ./bin/file_management.o ./bin/main.o $(LDFLAGS) $(LDLIBS) -o ./bin/main.exe

run:
	./bin/main.exe

clean:
	rm -rf ./bin/*.o ./bin/*.exe
