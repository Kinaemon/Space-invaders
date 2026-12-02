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

class Ship : public GameObject{
private:
    int hp;
    int attackDamage;
public:
    Ship(int pos_x, int pos_y, char symbol, Team team, int hp, int attackDamage):
        GameObject(pos_x, pos_y, symbol, team), hp(hp), attackDamage(attackDamage){};

    int getHp() const{
        return hp;
    }
    int getDamage() const{
        return attackDamage;
    }
    void takeDamage(int damage) {
        if (damage <= 0 || !isAlive())
            return;
        hp -= damage;
        if (hp <= 0){
            destroy();
        }
    }
};

class Player : public Ship{
public:
    Player(int pos_x, int pos_y, int hp, int damage) :
        Ship(pos_x, pos_y, 'A', Team::PLAYER, hp, damage){};
};

class Enemy : public Ship{
public:
    Enemy(int pos_x, int pos_y, int hp, int damage) :
        Ship(pos_x, pos_y, 'W', Team::ENEMY, hp, damage){};
    
    void update() override {};
};

class Bullet : public GameObject{
private:
    int damage;
public:
    Bullet(int pos_x, int pos_y, Team team, int damage) :
        GameObject(pos_x, pos_y, '|', team), damage(damage){};

    void update() override {
        if (getTeam() == Team::PLAYER)
            move(0, -1);
        else move(0, 1);
    };
    int getDamage() const{
        return damage;
    }
};