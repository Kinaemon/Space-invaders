#pragma once
#include "GameObject.h"
#include <random>
#include <vector>


class World{
private:
    int width;
    int height;

    Player player;
    std::vector<Enemy> enemies;
    std::vector<Bullet> bullets;
    std::mt19937 generator{std::random_device{}()};

    void checkCollision();
    void updateBullets(double dt);
    void updateEnemies(double dt);
    void updatePlayer(double dt);
    bool canMoveEnemies() const;
    void enemyShoot();
    void updateEnemyMove(double dt);
    void updateEnemyShoot(double dt);

    double bulletSumDt = 0.0;
    double playerShootSumDt = playerShootDt;
    double enemyMoveSumDt = 0.0;
    double enemyShootSumDt = 0.0;
    int enemyDirection = 1;
    static constexpr double enemyShootDt = 0.8; 
    static constexpr double playerShootDt = 0.2;
    static constexpr double enemyMoveDt = 0.5;
    static constexpr double bulletMoveDt = 0.1;
public:
    World(int width, int height):
        width(width),
        height(height),
        player(Player(width / 2, height - 1, 100)){}

    int getWidth() const;
    int getHeight() const;

    void playerMove(int dx);
    void playerShoot();
    void update(double dt);
    void removeDestroyedObj();
    bool spawnWave(int rows, int cols, int spacingX, int spacingY);
    bool victory() const;
    bool defeat() const;

    const Player& getPlayer() const;
    const std::vector<Bullet>& getBullets() const;
    const std::vector<Enemy>& getEnemies() const;
};