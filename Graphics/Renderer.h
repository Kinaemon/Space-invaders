#pragma once
#include <ncurses.h>
#include <string>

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
    void drawCentered(int y, const std::string& text){
        int x = (getWidth() - text.size()) / 2;
        draw(x, y, text);
    }
    void draw(int x, int y, char symbol){
        mvaddch(y, x, symbol);
    }
    void draw(int x, int y, const std::string& text){
        mvaddstr(y, x, text.c_str());
    }
    void clear(){
        erase();
    }
    void display(){
        refresh();
    }
};