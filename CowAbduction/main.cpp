#include<iostream>
#include<sstream>
#include<vector>
#include <cstdlib>
#include <ctime>
#include"SFML\Graphics.hpp"
#include"SFML\Window.hpp"
#include"SFML\System.hpp"

using namespace sf;

class Cow : public RectangleShape
{
public:
	float initPosX = 0.f;
	float initPosY = 0.f;
	bool movingRight = true;

	Cow(Vector2f sizeParam) 
	{
		this->setSize(sizeParam);
	}

	void SetInitialPosition(float x, float y) 
	{
		this->initPosX = x;
		this->initPosY = y;
	}

	void Roam() 
	{
		// en cada frame se checa si cada vaca esta a cierta distancia de su posicion inicial. si estan a menos de 100 de distancia
		// hacia la derecha, entonces se moveran hacia la derecha. si no, se moveran hacia la izquierda hasta que lleguen a su posicion inicial
		// logrando que tengan un movimiento de izquierda a derecha constante.

		if (this->movingRight)
		{
			this->move(0.5f, 0.f);
			if (this->getPosition().x >= this->initPosX + 100.f)
				this->movingRight = false;
		}
		else
		{
			this->move(-0.5f, 0.f);
			if (this->getPosition().x <= this->initPosX - 100.f)
				this->movingRight = true;
		}
	}
};

void handlePlayerCameraMovement(RectangleShape& player, View& view, const float& viewSpeed, const float& dt) 
{
	if (Keyboard::isKeyPressed(Keyboard::A))
	{
		player.move(-viewSpeed * dt, 0.f);
	}
	else if (Keyboard::isKeyPressed(Keyboard::D))
	{
		player.move(viewSpeed * dt, 0.f);
	}
	if (Keyboard::isKeyPressed(Keyboard::W))
	{
		player.move(0.f, -viewSpeed * dt);
	}
	else if (Keyboard::isKeyPressed(Keyboard::S))
	{
		player.move(0.f, viewSpeed * dt);
	}

	// Mover view (camara) cuando el jugador se acerca a los bordes
	if (player.getPosition().x > view.getCenter().x)
	{
		view.move(viewSpeed * dt, 0.f);
	}
	else if (player.getPosition().x < view.getCenter().x)
	{
		view.move(-viewSpeed * dt, 0.f);
	}
	if (player.getPosition().y > view.getCenter().y)
	{
		view.move(0.f, viewSpeed * dt);
	}
	else if (player.getPosition().y < view.getCenter().y)
	{
		view.move(0.f, -viewSpeed * dt);
	}
}


int getRandomInt(int rngMin, int rngMax)
{
	int range = rngMax - rngMin + 1;

	// se usa rand de este modo (y no srand(time(0))) para evitar que llamadas subsecuentes en el mismo segundo
	// den el mismo resultado
	return rand() % range + rngMin;
}

int main()
{
	//---INITIALIZATION---
	const int SCREEN_WIDTH = 1920;
	const int SCREEN_HEIGHT = 1080;

	// se define srand(time(0)) solo una vez al principio para evitar el problema de llamarlo
	// cada vez que se genera un numero random y al hacer esto varias veces en un segundo obtener el mismo resultado siempre
	srand(static_cast<unsigned>(time(0)));

	float gridSizeF = 100.f;
	const int mapSize = 30;

	unsigned gridSizeU = static_cast<unsigned>(gridSizeF);
	float dt = 0.f;
	Clock dtClock;

	Texture grassTexture;
	grassTexture.loadFromFile("Textures/grass.png");

	Texture playerTexture;
	playerTexture.loadFromFile("Textures/player.png");

	Texture cowTexture;
	cowTexture.loadFromFile("Textures/cow.png");

	std::vector<Cow> cows;
	
	// Se generan vacas en puntos aleatorios del mapa
	for (size_t i = 0; i < 20; i++)
	{
		Cow cow(Vector2f(75.f, 75.f));
		cow.setTexture(&cowTexture);

		float posX = (float)getRandomInt(0, (gridSizeF * mapSize) - (gridSizeF * 2));
		float posY = (float)getRandomInt(0, (gridSizeF * mapSize) - (gridSizeF * 2));

		cow.setPosition(posX, posY);
		cow.SetInitialPosition(posX, posY);

		// se le da una direccion de movimiento aleatoria a cada vaca
		cow.movingRight = getRandomInt(0,1) == 1 ? true : false;

		cows.push_back(cow);
	}

	RenderWindow window(VideoMode(1920, 1080), "Cow Abduction");
	window.setFramerateLimit(120);

	View view;
	view.setSize(1920.f, 1080.f);
	view.setCenter(window.getSize().x / 2.f, window.getSize().y / 2.f);
	float viewSpeed = 500.f;

	std::vector<std::vector<RectangleShape>> tileMap;

	tileMap.resize(mapSize, std::vector<RectangleShape>());

	// en este ciclo se llena el dato (mas no se dibujan) los tiles que llenaran la pantalla
	for (int x = 0; x < mapSize; x++)
	{
		tileMap[x].resize(mapSize, RectangleShape());
		for (int y = 0; y < mapSize; y++)
		{
			tileMap[x][y].setSize(Vector2f(gridSizeF, gridSizeF));
			tileMap[x][y].setFillColor(Color::White);
			tileMap[x][y].setOutlineThickness(1.f);
			tileMap[x][y].setOutlineColor(Color::Black);
			tileMap[x][y].setTexture(&grassTexture);
			tileMap[x][y].setPosition(x * gridSizeF, y * gridSizeF);
		}
	}

	int fromX = 0;
	int toX = 0;
	int fromY = 0;
	int toY = 0;

	RectangleShape player(Vector2f(150.f, 150.f));

	// se coloca al centro en el player para que este en el centro del view (el view se coloca en el centro de la pantalla tambien mas arriba)
	// hecho para lograr que el view se mueva junto con el jugador
	player.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f);
	player.setTexture(&playerTexture);

	while (window.isOpen())
	{
		dt = dtClock.restart().asSeconds();

		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
				window.close();
		}

		//---UPDATE---
		for ( int i = 0; i < cows.size(); i++ )
			cows[i].Roam();
		

		handlePlayerCameraMovement(player, view, viewSpeed, dt);

		//---RENDER---
		window.clear();

		//Render game elements
		window.setView(view);

		// se define cierto rango de tiles para no mostrarlos todos
		fromX = view.getCenter().x / gridSizeF - 15;
		toX = view.getCenter().x / gridSizeF + 16;
		fromY = view.getCenter().y / gridSizeF - 15;
		toY = view.getCenter().y / gridSizeF + 16;

		// se evita que las variables salgan del rango del mapsize
		if (fromX < 0)
			fromX = 0;
		else if (fromX >= mapSize)
			fromX = mapSize - 1;

		if (toX < 0)
			toX = 0;
		else if (toX >= mapSize)
			toX = mapSize - 1;

		if (fromY < 0)
			fromY = 0;
		else if (fromY >= mapSize)
			fromY = mapSize - 1;

		if (toY < 0)
			toY = 0;
		else if (toY >= mapSize)
			toY = mapSize - 1;

		for (int x = fromX; x < toX; x++)
		{
			for (int y = fromY; y < toY; y++)
			{
				window.draw(tileMap[x][y]);
			}
		}

		for (RectangleShape cow : cows)
			window.draw(cow);

		window.draw(player);
		window.setView(window.getDefaultView());
		window.display();
	}
	return 0;
}