#pragma once

enum class Team{
    PLAYER,
    ENEMY
};


class GameObject{
private:
    int pos_x;
    int pos_y;
    bool alive = true;
    char symbol;
    Team team;

public:
    virtual ~GameObject() = default;
    GameObject(int pos_x, int pos_y, char symbol, Team team): 
    pos_x(pos_x), pos_y(pos_y), symbol(symbol), team(team){}

    int getX() const{
        return pos_x;
    }
    int getY() const{
        return pos_y;
    }
    char getSymbol() const{
        return symbol;
    }
    Team getTeam() const{
        return team;
    }
    bool isAlive() const{
        return alive;
    }

    void destroy(){
        alive = false;
    }
    void move(int dx, int dy){
        pos_x += dx;
        pos_y += dy;
    }

    bool isColliding(const GameObject& other) const{
        return (other.pos_x == pos_x && other.pos_y == pos_y);
    }

    virtual void update(){};
};

class Player : public GameObject{
private:
    int health = 100;

public:
    Player(int pos_x, int pos_y) : GameObject(pos_x, pos_y, 'A', Team::PLAYER){};
    int get_hp() const{
        return health;
    }
};

class Enemy : public GameObject{
private:
    int health = 10;

public:
    Enemy(int pos_x, int pos_y) : GameObject(pos_x, pos_y, 'W', Team::ENEMY){};
    int get_hp() const{
        return health;
    }
    
    void update() override {};
};

class Bullet : public GameObject{
public:
    Bullet(int pos_x, int pos_y, Team team) : GameObject(pos_x, pos_y, '|', team){};

    void update() override {
        if (getTeam() == Team::PLAYER)
            move(0, -1);
        else move(0, 1);
    };
};