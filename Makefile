NAME = computor

FLAGS = -Wall -Wextra -Werror -std=c++17 -O2

SRCS = $(wildcard src/*.cpp)

HEADERS = $(wildcard include/*.hpp)

OBJS = $(patsubst src/%.cpp,objects/%.o,$(SRCS))

all: $(NAME)

objects/%.o: src/%.cpp $(HEADERS)
	@mkdir -p objects
	c++ $(FLAGS) -c $< -o $@

$(NAME): $(OBJS)
	c++ $(FLAGS) $^ -o $@

clean:
	rm -rf objects

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
