#include<iostream>
#include<sstream>
#include<vector>
#include"SFML\Graphics.hpp"
#include"SFML\Window.hpp"
#include"SFML\System.hpp"

using namespace sf;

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

void drawTileMap() 
{

}

int main()
{
	//---INITIALIZATION---
	float gridSizeF = 100.f;
	unsigned gridSizeU = static_cast<unsigned>(gridSizeF);
	float dt = 0.f;
	Clock dtClock;

	Texture grassTexture;
	grassTexture.loadFromFile("Textures/grass.png");

	Texture playerTexture;
	playerTexture.loadFromFile("Textures/player.png");

	Texture cowTexture;
	cowTexture.loadFromFile("Textures/cow.png");

	RectangleShape movingCow(Vector2f(100.f, 100.f));
	movingCow.setTexture(&cowTexture);
	Vector2f cowPosition(500.f, 500.f);
	float rectSpeed = 50.f;

	RenderWindow window(VideoMode(1920, 1080), "Cow Abduction");
	window.setFramerateLimit(120);

	View view;
	view.setSize(1920.f, 1080.f);
	view.setCenter(window.getSize().x / 2.f, window.getSize().y / 2.f);
	float viewSpeed = 500.f;

	const int mapSize = 100;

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

	RectangleShape player(Vector2f(gridSizeF, gridSizeF));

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

		// Movimiento de izquierda a derecha de vaca
		cowPosition.x += rectSpeed * dt;

		// rebote simple
		if (cowPosition.x > 800.f || cowPosition.x < 200.f)
			rectSpeed = -rectSpeed;

		movingCow.setPosition(cowPosition);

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

		window.draw(movingCow);
		window.draw(player);
		window.setView(window.getDefaultView());
		window.display();
	}
	return 0;
}