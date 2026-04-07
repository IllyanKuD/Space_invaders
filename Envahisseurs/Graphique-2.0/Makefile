
# --- Variables ---
CC = gcc
# On définit les drapeaux de compilation (le dossier SDL2 est crucial)
CFLAGS = -Wall -I/usr/include/SDL2
# On définit les bibliothèques (le chemin complet pour le TTF règle ton bug)
LIBS = -lSDL2 /usr/lib/x86_64-linux-gnu/libSDL2_ttf-2.0.so.0 -lm

# Fichiers
SOURCES = libgraph.c
OBJETS = $(SOURCES:.c=.o)
CIBLE = libgraph.a
EXE = tp

# --- Règles ---

# Par défaut, on veut l'exécutable
all: $(EXE)

# Règle pour créer l'exécutable final
$(EXE): main.o $(CIBLE)
	$(CC) main.o $(CIBLE) -o $(EXE) $(LIBS)
	@echo "-------------------------------------------------------"
	@echo "Compilation terminée ! Lancez le jeu avec : ./$(EXE)"
	@echo "-------------------------------------------------------"

# Règle pour créer la bibliothèque statique
$(CIBLE): $(OBJETS)
	ar rcs $@ $^

# Règle générique pour les fichiers .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage
clean:
	rm -f *.o *.a $(EXE)
	@echo "Dossier nettoyé."
