CC := gcc -std=c11 
CXX := g++ -std=c++20
FLAGS = -Wall -Werror -Wextra 
LDFLAGS := -lgtest -lgtest_main -lpthread


TETRIS_BACKEND = brick_game/tetris/backend.c
TETRIS_GAME = brick_game/both/game.c
FRONTEND = gui/cli/frontend.c


SNAKE_MODEL = brick_game/snake/model/model.cpp
SNAKE_GAME = brick_game/both/game.cpp

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
	PREFIX = $(HOME)/brick_games
    OPEN_CMD = open
else
	PREFIX = /usr/local/brick_games
    OPEN_CMD = xdg-open
endif
INSTALLBINDIR = $(PREFIX)/game
INSTALLLIBDIR = $(PREFIX)/lib

DOC_DIR = docs
REPORT_DIR = report
COVDIR = cov_info

GCOV_FLAGS = -fprofile-arcs -ftest-coverage
LCOV_EXCLUDE = '*/tests/*' '*/usr/*' '*/opt/homebrew/*' '*/gtest/*' '*/catch/*'

QT_DESKTOP_DIR = gui/desktop




all: tetris snake desktop 

tetris.a: tetris_backend.o tetris_game.o
	ar rcs tetris.a tetris_backend.o tetris_game.o

snake.a: snake_model.o snake_game.o
	ar rcs snake.a snake_model.o snake_game.o

tetris: tetris.a frontend.o 
	$(CC) $(FLAGS) -lncurses -o tetris frontend.o tetris.a

snake: snake.a frontend.o
	$(CXX) $(FLAGS) -lncurses -o snake frontend.o snake.a

install: all 
	mkdir -p "$(INSTALLBINDIR)"
	install -m 755 tetris "$(INSTALLBINDIR)/tetris"
	install -m 755 snake "$(INSTALLBINDIR)/snake"
	mkdir -p "$(INSTALLLIBDIR)"
	install -m 644 tetris.a "$(INSTALLLIBDIR)/tetris.a"
	install -m 644 snake.a "$(INSTALLLIBDIR)/snake.a"
	mkdir -p "$(INSTALLBINDIR)"
ifeq ($(UNAME_S),Darwin)
	install -m 755 $(QT_DESKTOP_DIR)/build/tetris.app/Contents/MacOS/tetris  "$(INSTALLBINDIR)/tetris_desktop"
	install -m 755 $(QT_DESKTOP_DIR)/build/snake.app/Contents/MacOS/snake  "$(INSTALLBINDIR)/snake_desktop"
else
	install -m 755 $(QT_DESKTOP_DIR)/build/tetris "$(INSTALLBINDIR)/tetris_desktop"
	install -m 755 $(QT_DESKTOP_DIR)/build/snake "$(INSTALLBINDIR)/snake_desktop"
endif
uninstall:
	rm -f "$(INSTALLBINDIR)/tetris"
	rm -f "$(INSTALLBINDIR)/snake"
	rm -f "$(INSTALLLIBDIR)/tetris.a"
	rm -f "$(INSTALLLIBDIR)/snake.a"
	rm -f "$(INSTALLBINDIR)/tetris_desktop"
	rm -f "$(INSTALLBINDIR)/snake_desktop"


clean:
	rm -rf *.o *.a tetris snake snake_tests $(TEST_EXE) $(DOC_DIR) $(REPORT_DIR) $(COVDIR) $(PREFIX) *.gcda *.gcno *.info *.tar.gz *.txt *.css *.html
	rm -rf $(QT_DESKTOP_DIR)/build
	rm -rf $(QT_DESKTOP_DIR)/ui_desktop/build
tetris_backend.o: $(TETRIS_BACKEND)
	$(CC) $(FLAGS) -c $< -o $@

tetris_game.o: $(TETRIS_GAME)
	$(CC) $(FLAGS) -c $< -o $@

snake_model.o: $(SNAKE_MODEL)
	$(CXX) $(FLAGS) -c $< -o $@

snake_game.o: $(SNAKE_GAME)
	$(CXX) $(FLAGS) -c $< -o $@

frontend.o: $(FRONTEND)
	$(CC) $(FLAGS) -c $< -o $@

test: snake_tests
	./snake_tests

tests.o : tests/tests.cpp 
	$(CXX) $(FLAGS) -c tests/tests.cpp -o tests.o


snake_tests : tests.o  $(SNAKE_MODEL) $(SNAKE_GAME)
	$(CXX) $(FLAGS) tests.o $(SNAKE_MODEL)  $(SNAKE_GAME) -o snake_tests $(LDFLAGS)


gcov_report: clean
	$(MAKE) FLAGS="$(FLAGS) -fprofile-arcs -ftest-coverage" \
	        LDFLAGS="$(LDFLAGS) -fprofile-arcs -ftest-coverage" snake_tests 
	./snake_tests
	gcovr --root . --exclude 'tests/*' --html --html-details -o coverage.html
	$(OPEN_CMD) coverage.html || true  > cov_dir

dvi:
	doxygen Doxyfile
ifeq ($(UNAME_S),Darwin)
	@$(OPEN_CMD)  $(DOC_DIR)/html/index.html
else
	@echo "HTML-документация доступна в $(DOC_DIR)/html/index.html"
endif

dist: clean
	mkdir -p brick_games_dist/src
	cp -r brick_game gui tests Makefile brick_games_dist/src
	tar -czf brick_games.tar.gz brick_games_dist
	rm -rf brick_games_dist

desktop:
	mkdir -p $(QT_DESKTOP_DIR)/build
	cd $(QT_DESKTOP_DIR)/build && cmake -DCMAKE_PREFIX_PATH="/Users/anastasiatrufanova/Qt/6.9.2/macos/lib/cmake" ../../../../src/gui/desktop/ui_desktop && make

tetris_desktop: 
	./gui/desktop/build/tetris.app/Contents/MacOs/tetris

snake_desktop: 
	./gui/desktop/build/snake.app/Contents/MacOs/snake
