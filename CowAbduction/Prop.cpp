#include "Prop.h"
#include "Globals.h"

Prop::Prop(Vector2f scale, Texture& texture)
{
	this->setTexture(texture);
	this->setScale(scale.x * scaleX, scale.y * scaleY);
}

void Prop::SetInitialPosition(float x, float y)
{
	this->initPosX = x;
	this->initPosY = y;
}