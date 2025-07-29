#include "Utils.h"
#include "Constants.h"

int getRandomInt(int rngMin, int rngMax)
{
	int range = rngMax - rngMin + 1;

	// se usa rand de este modo (y no srand(time(0))) para evitar que llamadas subsecuentes en el mismo segundo
	// den el mismo resultado
	return rand() % range + rngMin;
}

//void spawnPropAt(Texture& propTexture, std::vector<Prop>& props, Vector2f size, float posX, float posY)
//{
//	Prop prop(size, propTexture);
//
//	prop.setPosition(posX, posY);
//	prop.SetInitialPosition(posX, posY);
//
//	props.push_back(prop);
//}

void spawnProp(Texture& propTexture, std::vector<Prop>& props, Vector2f size)
{
	bool buscarNuevaPosicion = false;
	int intentos = 0;

	Prop prop(size, propTexture);

	float posX;
	float posY;

	// Se verifica que el nuevo prop no se sobreponga a ningun otro prop y en caso de que si
	// se le otorgara una nueva posicion hasta que no colisione con ningun otro prop
	do
	{
		posX = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));
		posY = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));

		prop.setPosition(posX, posY);
		prop.SetInitialPosition(posX, posY);

		for (size_t i = 0; i < props.size(); i++)
		{
			if (props[i].getGlobalBounds().intersects(prop.getGlobalBounds()))
			{
				buscarNuevaPosicion = true;
				intentos++;
			}
		}
	} while (buscarNuevaPosicion && intentos < 200);

	props.push_back(prop);
}


void spawnCow(Texture& cowTexture, Texture& metalCowTexture, std::vector<Cow>& cows)
{
	// cada vaca tiene una probailidad del x% (1 de x opciones) de ser metal cow (le restaura el 50% de vida
	// al jugador al ser abducida)
	bool isMetalCow = getRandomInt(0, 9) == 1 ? true : false;

	Texture& texture = isMetalCow ? metalCowTexture : cowTexture;

	float posX = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));
	float posY = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));

	Cow cow(Vector2f(75.f, 75.f), isMetalCow, texture);

	cow.setPosition(posX, posY);
	cow.SetInitialPosition(posX, posY);

	// se le da una direccion de movimiento aleatoria a cada vaca
	cow.movingRight = getRandomInt(0, 1) == 1 ? true : false;

	cows.push_back(cow);
}

void spawnFarmer(Texture& farmerTexture, std::vector<Farmer>& farmers)
{
	bool isSoldier = false;

	Farmer farmer(Vector2f(67.f, 67.f), isSoldier, farmerTexture);

	float posX = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));
	float posY = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));

	farmer.setPosition(posX, posY);
	farmer.SetInitialPosition(posX, posY);

	// se le da una direccion de movimiento aleatoria a cada farmer
	farmer.movingRight = getRandomInt(0, 1) == 1 ? true : false;

	farmers.push_back(farmer);
}

void spawnSoldier(Texture& soldierTexture, Texture& metalSoldierTexture, std::vector<Farmer>& soldiers)
{
	bool isSoldier = true;

	// cada soldier tiene una probailidad del x% (1 de x opciones) de ser metal soldier (le restaura el 50% de vida
	// al jugador al ser eliminado)
	bool isMetalSoldier = getRandomInt(0, 7) == 1 ? true : false;

	Farmer soldier(Vector2f(67.f, 67.f), isSoldier, soldierTexture);

	float posX = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));
	float posY = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));

	soldier.setPosition(posX, posY);
	soldier.SetInitialPosition(posX, posY);
	
	if (isMetalSoldier)
	{
		soldier.isMetalSoldier = true;
		soldier.setTexture(&metalSoldierTexture);
	}

	// se le da una direccion de movimiento aleatoria a cada farmer
	soldier.movingRight = getRandomInt(0, 1) == 1 ? true : false;

	soldiers.push_back(soldier);
}

void handleEnemyProjectiles(const float& dt, std::vector<Projectile>& projectiles, Player& player) 
{
	if (player.damageReceivedClock.getElapsedTime().asSeconds() >= 0.25f && 
		player.hpRestoredClock.getElapsedTime().asSeconds() >= 0.25f)
	{
		// cada cuarto de segundo despues de que el jugador haya sido atacado (o curado)
		// se le restablece su color original
		player.setFillColor(Color::White);
	}

	for (size_t i = 0; i < projectiles.size(); i++)
	{
		projectiles[i].move(projectiles[i].direction * dt * 800.f);

		// los proyectiles se borran cuando salen de la pantalla
		if (projectiles[i].getPosition().y <= 0 || projectiles[i].getPosition().y >= (GRID_SIZE_F * MAP_SIZE) - GRID_SIZE_F)
		{
			projectiles.erase(projectiles.begin() + i);
		}
	}

	// Colision de proyectiles del enemigo con el jugador
	for (size_t i = 0; i < projectiles.size(); i++)
	{
		if (projectiles[i].getGlobalBounds().intersects(player.getGlobalBounds()))
		{
			projectiles.erase(projectiles.begin() + i);
			player.hp--;

			// se le da al jugador un contorno rojo despues de haber sido atacado
			player.damageReceivedClock.restart();
			player.setFillColor(Color::Red);
		}
	}
}

