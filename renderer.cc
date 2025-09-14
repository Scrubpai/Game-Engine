#include <ncurses.h>
#include "renderer.h"
using namespace std;

const int ROWS = 25;
const int COLUMNS = 80;
const int CURSOR_ROW = 25;
const int CURSOR_COL = 0;

Renderer::Renderer() {
    initscr();
    if (has_colors() == FALSE) {
        endwin();
		printf("Your terminal does not support color\n");
		exit(1);
    }
	start_color();
	init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_BLUE, COLOR_BLACK);
    init_pair(5, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(6, COLOR_CYAN, COLOR_BLACK);
    init_pair(7, COLOR_WHITE, COLOR_BLACK);
    raw();
    noecho();
    keypad(stdscr, TRUE);
    move(CURSOR_ROW, CURSOR_COL);
}

void Renderer::draw(int row, int col, char ch, int color) {
    attron(COLOR_PAIR(color));
    mvaddch(row, col, ch | A_BOLD);
    attroff(COLOR_PAIR(color));
}

void Renderer::drawString(int row, int col, const string &str) {
    attron(COLOR_PAIR(7));
    attron(A_BOLD);
    mvprintw(row, col, str.c_str());
    attroff(COLOR_PAIR(7));
    attroff(A_BOLD);
}

void Renderer::drawStringPair(int row, int col, const string &str1, const string &str2) {
    attron(COLOR_PAIR(7));
    attron(A_BOLD);
    mvprintw(row, col, "%-10s %-5s", str1.c_str(), str2.c_str());
    attroff(COLOR_PAIR(7));
    attroff(A_BOLD);
}

void Renderer::drawPair(int row, int col, const string &str1, int value) {
    attron(COLOR_PAIR(7));
    attron(A_BOLD);
    mvprintw(row, col, "%-10s %-5d", str1.c_str(), value);
    attroff(COLOR_PAIR(7));
    attroff(A_BOLD);
}

char Renderer::getInput() {
    char ch = getch();
    return ch;
}

string Renderer::getUsername() {
    // Create a buffer to store user input
    char username[51];
    echo(); // Enable echoing input
    mvgetnstr((ROWS / 2) + 6, (COLUMNS - 19) / 2 + 21, username, 50);
    noecho(); // Disable echoing input
    string user(username);
    nodelay(stdscr, TRUE);
    return user;
}

void Renderer::clearScreen() {
    clear();
}

void Renderer::update() {
    move(CURSOR_ROW, CURSOR_COL);
    refresh();
}

void Renderer::updateScores() {
    nodelay(stdscr, FALSE);
    refresh();
    getch();
}

Renderer::~Renderer() {
    endwin();
}
