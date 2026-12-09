# Makefile pentru Sistemul de Gestiune Grafuri

# Compilator
CC = gcc

# Flag-uri de compilare
CFLAGS = -Wall -Wextra -std=c11 -O2 -g

# Nume executabil
TARGET = graf

# Fișiere sursă
SOURCES = graf_main.c graf_functii.c

# Fișiere header
HEADERS = graf.h

# Fișiere obiect
OBJECTS = $(SOURCES:.c=.o)

# Regula implicită
all: $(TARGET)

# Compilare executabil
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)
	@echo "Compilare finalizata cu succes!"
	@echo "Rulati cu: ./$(TARGET)"

# Compilare fișiere obiect
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Curățare fișiere intermediare
clean:
	rm -f $(OBJECTS) $(TARGET)
	@echo "Fisiere curatate!"

# Curățare completă (inclusiv fișiere de test)
cleanall: clean
	rm -f *.txt
	@echo "Curatare completa efectuata!"

# Rebuild complet
rebuild: clean all

# Rulare program
run: $(TARGET)
	./$(TARGET)

# Testare cu valgrind (pentru detectare memory leaks)
valgrind: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

# Ajutor
help:
	@echo "Comenzi disponibile:"
	@echo "  make          - Compileaza programul"
	@echo "  make clean    - Sterge fisierele obiect si executabilul"
	@echo "  make cleanall - Sterge tot (inclusiv fisiere de test)"
	@echo "  make rebuild  - Recompileaza de la zero"
	@echo "  make run      - Compileaza si ruleaza programul"
	@echo "  make valgrind - Testeaza pentru memory leaks"
	@echo "  make help     - Afiseaza acest mesaj"

.PHONY: all clean cleanall rebuild run valgrind help
