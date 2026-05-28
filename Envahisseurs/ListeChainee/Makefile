# =========================
# COMPILATEUR
# =========================
CC      = gcc
CFLAGS  = -Wall -Wextra -g

# =========================
# DOSSIERS
# =========================
GRAPH_DIR = ../Graphique-2.0

# =========================
# SOURCES
# =========================
SRCS = main.c \
       plateau.c \
       monstre.c \
       generation_monstre.c \
       bombe.c \
       vaisseau.c \
       collisions.c \
       trool.c \
       god.c \
       score.c \
       $(GRAPH_DIR)/libgraph.c

# =========================
# OBJETS
# =========================
OBJS = $(SRCS:.c=.o)

# =========================
# EXECUTABLE
# =========================
NAME = monstre

# =========================
# LIBS
# =========================
LIBS = -lSDL2 -lSDL2_ttf

# =========================
# REGLE PRINCIPALE
# =========================
all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LIBS)

# =========================
# COMPILATION .o
# =========================
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# =========================
# CLEAN
# =========================
clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

# =========================
# PHONY
# =========================
.PHONY: all clean fclean re
