CC = g++
NAME = processor
CFLAGS = -I ./Include
HEADERS = $(wildcard Include/*.h)
SOURCES = $(wildcard Src/*.cpp)
SRC = $(patsubst %.cpp, build/%.o, $(notdir $(SOURCES)))

all: createDir $(NAME)

$(NAME): $(SRC)
	$(CC) $(SRC) -o $@.x

createDir:
	mkdir -p build

build/%.o: Src/$(notdir %.cpp)
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY : clean
clean:
	rm -f -r build
	rm -f *.x
	rm -f *.o
