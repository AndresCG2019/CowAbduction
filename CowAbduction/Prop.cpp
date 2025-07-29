#include "Prop.h"

Prop::Prop(Vector2f sizeParam, Texture& texture)
{
	this->setSize(sizeParam);
	this->setTexture(&texture);
}

void Prop::SetInitialPosition(float x, float y)
{
	this->initPosX = x;
	this->initPosY = y;
}