#pragma once
#include<cstdlib>
#include"SFML\Graphics.hpp"
#include"SFML\Window.hpp"
#include"SFML\System.hpp"
#include"Cow.h"
#include"Farmer.h"
#include"Player.h"
#include"Prop.h"

using namespace sf;

int getRandomInt(int rngMin, int rngMax);

void spawnProp(Texture& propTexture, std::vector<Prop>& props, Vector2f size);

//void spawnPropAt(Texture& propTexture, std::vector<Prop>& props, Vector2f size, float posX, float posY);

void spawnCow(Texture& cowTexture, Texture& metalCowTexture, std::vector<Cow>& cows);

void spawnFarmer(Texture& farmerTexture, std::vector<Farmer>& farmers);

void spawnSoldier(Texture& soldierTexture, Texture& metalSoldierTexture, std::vector<Farmer>& soldiers);

void handleEnemyProjectiles(const float& dt,std::vector<Projectile>& projectiles, Player& player);
