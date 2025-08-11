#pragma once
#include"SFML\Graphics.hpp"
#include"SFML\Audio.hpp"

using namespace sf;

class Creature : public RectangleShape 
{
public:
	float initPosX = 0.f;
	float initPosY = 0.f;

	bool movingRight = true;

	void SetInitialPosition(float x, float y);

	void Roam(float dt);

// al usar herencia se utiliza protected para que solo las clases derivada puedan acceder a dichos miembros
protected:
	IntRect currentFrame;
	Clock animationTimer;

	// se usa virtual y se iguala a 0 para indicar que es un metodo virtual puro, osea que no tiene implementacion en la clase base
	// y solo la tiene en las clases derivadas por medio de override
	virtual void HandleAnimation() = 0;

private:

};
