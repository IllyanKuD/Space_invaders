# =========================
# COMPILATEUR
# =========================
CC      = gcc
CFLAGS  = -Wall -Wextra

# =========================
# DOSSIERS
# =========================
GRAPH_DIR = ../Graphique-2.0

# =========================
# SOURCES
# =========================
SRCS = main.c \
       monstre.c \
       bombe.c \
       vaisseau.c \
       collisions.c \
       trool.c \
       god.c \
       score.c \
       message_fin.c \
       $(GRAPH_DIR)/libgraph.c

# =========================
# OBJETS
# =========================
OBJS = $(SRCS:.c=.o)

# =========================
# EXECUTABLE
# =========================
NAME = SpaceInvaders_kuderski

# =========================
# LIBS
# =========================
LIBS = -lSDL2 -lSDL2_ttf

# =========================
# REGLES PRINCIPALES & OPTIONS
# =========================

all: release

# Cible Debug : ajoute -g pour gdb
debug: CFLAGS += -g
debug: $(NAME)

# Cible Release : 
release: CFLAGS += -O3
release: $(NAME)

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
	rm -f *~
	rm -f .\#* \#*#

fclean: clean
	rm -f $(NAME)

re: fclean all

# =========================
# PHONY
# =========================

.PHONY: all clean fclean re debug release
