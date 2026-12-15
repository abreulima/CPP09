NAME		= btc
CXX 		= c++
CXXFLAGS 	= -Wall -Werror -Wextra -std=c++98 -g -O0
SRCS		:= main.cpp BitcoinExchange.cpp

all: $(NAME)

$(NAME): $(SRCS)
	$(CXX)  $(SRCS) $(CXXFLAGS) -o $(NAME)

clean:

fclean:	clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
