#include "World.h"

int World::getWidth() const{
    return width;
}

int World::getHeight() const{
    return height;
}

void World::playerMove(int dx){
    int X = player.getX() + dx;
    if (X < getWidth() && X >= 0)
        player.move(dx, 0);
}

void World::playerShoot(){
    if(playerShootDt <= playerShootSumDt){
        playerShootSumDt = 0;
        bullets.emplace_back(player.getX(), player.getY() - 1, Team::PLAYER, player.getDamage());
    }
}

void World::removeDestroyedObj(){
    auto lambda = [](const auto& arg){
        return !arg.isAlive();
    };

    std::erase_if(bullets, lambda);
    std::erase_if(enemies, lambda);
}

void World::updateBullets(double dt){
    bulletSumDt += dt;
    
    while (bulletMoveDt <= bulletSumDt){
        for (auto& bullet : bullets){
            bullet.update();
            int Y = bullet.getY();
            if (Y < 0 || Y >= height)
                bullet.destroy();
        }
        checkCollision();
        removeDestroyedObj();
        bulletSumDt -= bulletMoveDt;
    }
}

bool World::canMoveEnemies() const{
    for (const auto& enemy : enemies){
        int enemyNextX = enemy.getX() + enemyDirection;
        if (enemyNextX >= getWidth() || enemyNextX < 0)
            return false;
    }
    return true;
}

void World::enemyShoot(){
    if (enemies.empty())
        return;
    std::uniform_int_distribution<size_t> distribution(0, enemies.size() - 1);
    size_t index = distribution(generator);
    const auto& enemy = enemies[index];
    if (enemy.getY() + 1 < height)
        bullets.emplace_back(enemy.getX(), enemy.getY() + 1, Team::ENEMY, enemy.getDamage());
}

void World::updateEnemyMove(double dt){
    enemyMoveSumDt += dt;
    while (enemyMoveDt <= enemyMoveSumDt){
        int dx = enemyDirection;
        int dy = 0;
        if (canMoveEnemies() == false){
            enemyDirection *= -1;
            dx = 0;
            dy = 1;
        }
        for (auto& enemy : enemies)
                enemy.move(dx, dy);
        checkCollision();
        removeDestroyedObj();
        enemyMoveSumDt -= enemyMoveDt;
    }
}

void World::updateEnemyShoot(double dt){
    enemyShootSumDt += dt;
    while (enemyShootDt <= enemyShootSumDt){
        enemyShoot();
        checkCollision();
        removeDestroyedObj();
        enemyShootSumDt -= enemyShootDt;
    }
}

void World::updateEnemies(double dt){
    updateEnemyMove(dt);
    updateEnemyShoot(dt);
}

void World::updatePlayer(double dt){
    playerShootSumDt += dt;
    player.update();
}

bool World::victory() const{
    return enemies.empty();
}

bool World::defeat() const{
    if (!player.isAlive())
        return true;
    for (const auto& enemy : enemies){
        if (enemy.getY() >= player.getY())
            return true;
    }
    return false;
}

void World::update(double dt){
    checkCollision();
    removeDestroyedObj();
    updateBullets(dt);
    updatePlayer(dt);
    updateEnemies(dt);
    checkCollision();
    removeDestroyedObj();
}

bool World::spawnWave(int rows, int cols, int spacingX, int spacingY){
    int constexpr startY = 1;
    if (rows <= 0 || cols <= 0 || spacingX <= 0 || spacingY <= 0)
        return false;
    
    if ((cols - 1) * spacingX + 1 > width || startY + spacingY * (rows - 1) >= height / 2)
        return false;
    
    if (!enemies.empty())
        return false;
    
    int startX = (width - ((cols - 1) * spacingX + 1)) / 2;
    for (int i = 0; i < rows; ++i){
        for (int j = 0; j < cols; ++j){
            int x = startX + j * spacingX;
            int y = startY + i * spacingY;
            enemies.emplace_back(x, y, 10, 20);
        }
    }
    return true;
}

void World::checkCollision(){
    for (auto& bullet : bullets){
        if (!bullet.isAlive())
            continue;
        if (bullet.getTeam() == Team::PLAYER){
            for (auto& enemy: enemies){
                if (enemy.isAlive() && bullet.isColliding(enemy)){
                    bullet.destroy();
                    enemy.takeDamage(bullet.getDamage());
                    break;
                }
            }
        } else if (player.isAlive() && bullet.isColliding(player)){
            bullet.destroy();
            player.takeDamage(bullet.getDamage());
        }
    }
}

const Player& World::getPlayer() const{
    return player;
}

const std::vector<Bullet>& World::getBullets() const{
    return bullets;
}

const std::vector<Enemy>& World::getEnemies() const{
    return enemies;
}