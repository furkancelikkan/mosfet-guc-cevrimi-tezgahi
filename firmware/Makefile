CC ?= gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Werror -Wdouble-promotion
test: test.c saglik.c tezgah.c
	$(CC) $(CFLAGS) -fsanitize=address,undefined $^ -o $@ -lm && ./$@
nasa_dene: nasa_dene.c saglik.c
	$(CC) $(CFLAGS) $^ -o $@ -lm
temizle:
	rm -f test nasa_dene
.PHONY: test temizle
