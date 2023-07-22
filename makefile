# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: minkyole <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/07/12 03:16:35 by minkyole          #+#    #+#              #
#    Updated: 2023/07/12 03:16:37 by minkyole         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

MANDATORY_DIR = mandatory
BONUS_DIR = bonus
NAME = pipex

.PHONY : clean fclean re all bonus

main:
	rm -f $(NAME)
	make -C $(MANDATORY_DIR) all
	cp $(MANDATORY_DIR)/$(NAME) ./

bonus:
	rm -f $(NAME)
	make -C $(BONUS_DIR) all
	cp $(BONUS_DIR)/$(NAME) ./

clean:
	make -C $(MANDATORY_DIR) fclean
	make -C $(BONUS_DIR) fclean

fclean:
	$(MAKE) clean
	rm -f $(NAME)

re:
	$(MAKE) fclean
	$(MAKE) all

all: 
	$(MAKE) main
