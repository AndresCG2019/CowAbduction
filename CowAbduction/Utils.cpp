#include "Utils.h"
#include "Constants.h"

int getRandomInt(int rngMin, int rngMax)
{
	int range = rngMax - rngMin + 1;

	// se usa rand de este modo (y no srand(time(0))) para evitar que llamadas subsecuentes en el mismo segundo
	// den el mismo resultado
	return rand() % range + rngMin;
}

void spawnProp(Texture& propTexture, std::vector<Prop>& props, Vector2f scale)
{
	bool buscarNuevaPosicion = false;
	int intentos = 0;

	Prop prop(scale, propTexture);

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


void spawnFarmer(std::vector<Farmer>& farmers, int wavesPassed)
{
	short type = FARMER_TYPES::NORMAL;

	Farmer farmer(type);

	float posX = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));
	float posY = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));

	farmer.setPosition(posX, posY);
	farmer.SetInitialPosition(posX, posY);

	// por cada oleada se aumenta la velocidad de ataque de los farmers hasta llegar al limite de 0.5 segundos
	farmer.shootCoolDownSeconds = farmer.shootCoolDownSeconds == 0.5 ? farmer.shootCoolDownSeconds :
	farmer.shootCoolDownSeconds - (wavesPassed * 0.3);

	// se le da una direccion de movimiento aleatoria a cada farmer
	farmer.movingRight = getRandomInt(0, 1) == 1 ? true : false;

	farmers.push_back(farmer);
}

void spawnSoldier(std::vector<Farmer>& soldiers, int wavesPassed)
{
	short type = FARMER_TYPES::SOLDIER;

	// cada soldier tiene una probabilidad del x% (1 de x opciones) de ser metal soldier (le restaura el 50% de vida
	// al jugador al ser eliminado)

	if (getRandomInt(0, 6) == 1)
		type = FARMER_TYPES::METAL_SOLDIER;

	Farmer soldier(type);

	float posX = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));
	float posY = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));

	soldier.setPosition(posX, posY);
	soldier.SetInitialPosition(posX, posY);

	// por cada oleada se aumenta la velocidad de ataque de los soldiers hasta llegar al limite de 0.5 segundos
	soldier.shootCoolDownSeconds = soldier.shootCoolDownSeconds == 0.5 ? soldier.shootCoolDownSeconds:
		soldier.shootCoolDownSeconds - (wavesPassed * 0.3);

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
		player.setColor(Color::White);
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
			player.hp -= projectiles[i].damage;

			player.damageSound.play();

			// se le da al jugador un contorno rojo despues de haber sido atacado
			player.damageReceivedClock.restart();
			player.setColor(Color::Red);
		}
	}
}

