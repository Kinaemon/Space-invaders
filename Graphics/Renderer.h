#pragma once
#include <ncurses.h>
#include <string>

enum class Color {
    Default = 0,
    Green = 1,
    Red = 2,
    Cyan = 3,
    Yellow = 4,
    White = 5
};

class Renderer{
private:
    bool colorsEnabled = false;
public:
    Renderer(){
        initscr();
        curs_set(0);
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        nodelay(stdscr, TRUE);
        if (has_colors() && start_color() == OK &&
            COLORS >= 8 && COLOR_PAIRS >= 6) {
            colorsEnabled = true;

            init_pair(1, COLOR_GREEN, COLOR_BLACK);
            init_pair(2, COLOR_RED, COLOR_BLACK);
            init_pair(3, COLOR_CYAN, COLOR_BLACK);
            init_pair(4, COLOR_YELLOW, COLOR_BLACK);
            init_pair(5, COLOR_WHITE, COLOR_BLACK);
        }
    }

    ~Renderer(){
        endwin();
    }

    Renderer(const Renderer& other) = delete;
    Renderer& operator=(const Renderer& other) = delete;

    int getWidth()const{
        return COLS;
    }
    int getHeight()const{
        return LINES;
    }
    void draw(int x, int y, char symbol, Color color) {
        int pair = COLOR_PAIR(static_cast<int>(color));
        if (colorsEnabled)
            attron(pair);
        mvaddch(y, x, symbol);
        if (colorsEnabled)
            attroff(pair);
    }

    void draw(int x, int y, const std::string& text, Color color) {
        int pair = COLOR_PAIR(static_cast<int>(color));
        if (colorsEnabled)
            attron(pair);
        mvaddstr(y, x, text.c_str());
        if (colorsEnabled)
            attroff(pair);
    }

    void drawCentered(int y, const std::string& text, Color color) {
        int x = (getWidth() - static_cast<int>(text.size())) / 2;
        if (x < 0)
            x = 0;
        draw(x, y, text, color);
    }

    void clear(){
        erase();
    }
    void display(){
        refresh();
    }
};