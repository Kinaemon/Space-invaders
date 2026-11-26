#pragma once
#include <ncurses.h>

class Renderer{
public:
    Renderer(){
        initscr();
        curs_set(0);
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        nodelay(stdscr, TRUE);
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
    void draw(int x, int y, char symbol){
        mvaddch(y, x, symbol);
    }
    void clear(){
        erase();
    }
    void display(){
        refresh();
    }
};