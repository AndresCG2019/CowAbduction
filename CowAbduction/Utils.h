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

void spawnProp(Texture& propTexture, std::vector<Prop>& props, Vector2f scale);

void spawnFarmer(std::vector<Farmer>& farmers, int wavesPassed);

void spawnSoldier(std::vector<Farmer>& soldiers, int wavesPassed);

void handleEnemyProjectiles(const float& dt,std::vector<Projectile>& projectiles, Player& player);
