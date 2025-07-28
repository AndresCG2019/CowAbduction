#pragma once
#include<cstdlib>
#include"SFML\Graphics.hpp"
#include"SFML\Window.hpp"
#include"SFML\System.hpp"
#include"Cow.h"
#include"Farmer.h"
#include"Player.h"

using namespace sf;

int getRandomInt(int rngMin, int rngMax);

int handleAbduction(Player& player, RectangleShape& beam, bool& abducting,
	std::vector<Cow>& cows, float dt);

void handlePlayerAtack(Player& player, std::vector<Projectile>& playerProjectiles, Texture& projTexture, float dt);

void handlePlayerCameraMovement(RectangleShape& player, View& view, const float& viewSpeed, const float& dt);

void spawnCow(Texture& cowTexture, Texture& metalCowTexture, float gridSizeF, const int& mapSize, std::vector<Cow>& cows);

void spawnFarmer(Texture& farmerTexture, float gridSizeF, const int& mapSize, std::vector<Farmer>& farmers);

void spawnSoldier(Texture& soldierTexture, Texture& metalSoldierTexture, float gridSizeF, const int& mapSize, std::vector<Farmer>& soldiers);

void handleEnemyProjectiles(const float& dt,std::vector<Projectile>& projectiles, const float& gridSizeF, const int& mapSize, Player& player);

void handlePlayerProjectiles(const float& dt, std::vector<Projectile>& projectiles, const float& gridSizeF, const int& mapSize, std::vector<Farmer>& farmers,
	std::vector<Farmer>& soldiers, Player& player);
