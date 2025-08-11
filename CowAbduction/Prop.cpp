#include "Prop.h"

Prop::Prop(Vector2f scale, Texture& texture)
{
	this->setScale(1.8f,1.8f);
	this->setTexture(texture);
}

void Prop::SetInitialPosition(float x, float y)
{
	this->initPosX = x;
	this->initPosY = y;
}