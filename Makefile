# ============================================================
# LOOKSTORE v1.0 — Makefile
# Compile tous les fichiers .c du dossier src/
# Cibles : all (compiler), clean (nettoyer), run (lancer)
# ============================================================

# Compilateur et options (exigence prof : gcc -Wall -Wextra)
CC      = gcc
CFLAGS  = -Wall -Wextra -Isrc

# Nom de l'exécutable final
TARGET  = lookstore

# Liste de tous les fichiers sources .c
SRCS    = src/main.c     \
          src/utils.c    \
          src/auth.c     \
          src/produit.c  \
          src/commande.c \
          src/stats.c

# Génère la liste des fichiers .o à partir des .c
OBJS    = $(SRCS:.c=.o)

# Cible par défaut : compile tout
all: $(TARGET)
	@echo ">>> Compilation reussie ! Executez : ./$(TARGET)"

# Édition des liens : assemble tous les .o en un exécutable
# -lm : nécessaire pour les fonctions mathématiques (sqrt dans stats.c)
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) -lm

# Compilation de chaque fichier .c en .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Crée les dossiers data/ et docs/ si absents
init:
	mkdir -p data docs
	@echo ">>> Dossiers data/ et docs/ crees."

# Lance le programme
run: all
	./$(TARGET)

# Nettoie les fichiers compilés (.o et l'exécutable)
clean:
	rm -f $(OBJS) $(TARGET)
	@echo ">>> Nettoyage termine."

# Nettoie aussi les données (remet à zéro la boutique)
clean-data:
	rm -f data/*.dat
	@echo ">>> Donnees effacees."

.PHONY: all clean run init clean-data
