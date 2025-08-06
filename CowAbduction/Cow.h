#pragma once
#include"SFML\Graphics.hpp"
#include"SFML\Audio.hpp"

using namespace sf;

class Cow : public RectangleShape
{
public:
	float initPosX = 0.f;
	float initPosY = 0.f;
	
	int abductionMeter = 0;
	int abductionMeterMax = 100;

	bool movingRight = true;
	bool isMetalCow = true;
	bool hidden = false;

	//Constructor simple de la clase Cow
	Cow(Vector2f sizeParam);

	//Constructor mas completo que permite especificar la textura y si es MetalCow o no
	Cow(Vector2f sizeParam, bool isMetalCow);

	void SetInitialPosition(float x, float y);

	void Roam(float dt);

	void Moo();

private:
	IntRect currentFrame;
	Clock animationTimer;

	void HandleAnimation();
	
	static Texture cowTexture; // Textura compartida (para no cargar la textura en cada instancia de la clase)
	static Texture metalCowTexture; // Textura compartida (para no cargar la textura en cada instancia de la clase)

	static SoundBuffer mooBuffer;
	static Sound mooSound;

	static bool textureLoaded;
	static bool bufferLoaded;

	static void LoadTextureOnce();
	static void LoadBufferOnce();
};
