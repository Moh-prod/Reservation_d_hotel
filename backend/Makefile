# ============================================================
#  HOTEL PRESTIGE — Makefile
# ============================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -Wpedantic -std=c99 -Isrc
LDFLAGS = -lm
TARGET  = hotel
SRCDIR  = src
SRCS    = $(SRCDIR)/main.c \
          $(SRCDIR)/utils.c \
          $(SRCDIR)/fichiers.c \
          $(SRCDIR)/chambres.c \
          $(SRCDIR)/reservations.c \
          $(SRCDIR)/clients.c
OBJS    = $(SRCS:.c=.o)

# ─── Cibles ───────────────────────────────────────────────
.PHONY: all clean run debug valgrind help

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)
	@echo ""
	@echo "  ✅  Compilation réussie → ./$(TARGET)"
	@echo ""

$(SRCDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	@mkdir -p data
	./$(TARGET)

debug: CFLAGS += -g -DDEBUG
debug: all

valgrind: debug
	valgrind --leak-check=full --track-origins=yes ./$(TARGET)

clean:
	rm -f $(SRCDIR)/*.o $(TARGET)
	@echo "  🧹  Nettoyage effectué."

help:
	@echo ""
	@echo "  make          — Compiler"
	@echo "  make run      — Compiler et exécuter"
	@echo "  make debug    — Compiler en mode debug"
	@echo "  make clean    — Supprimer les fichiers compilés"
	@echo "  make valgrind — Analyse mémoire"
	@echo ""
