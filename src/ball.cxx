#include "ball.h"

Ball::Ball()
{
    position = Vector2{0,0};
    radius = 10.0f;
    mass = 5.0f;
    velocity = Vector2{0,0};
}

Ball::Ball(float x, float y, float radius) :
position{Vector2{x, y}}, radius{radius}
{
    mass = 1.0f;
    velocity = Vector2{0,0};
}

Ball::Ball(Vector2 pos, float radius) : 
position{pos}, radius{radius}
{
    mass = 1.0f;
    velocity = Vector2{0,0};
}

void Ball::setPosition(Vector2 pos)
{
    position = pos;
}

void Ball::setPosition(float x, float y)
{
    position = Vector2{x, y};
}

void Ball::setRadius(float radius)
{
    this->radius = radius;
}

void Ball::setVelocity(float x, float y) 
{
    velocity = Vector2{x, y};
}

void Ball::setVelocity(Vector2 velocity)
{
    this->velocity = velocity;
}

void Ball::setMass(float mass) {
    this->mass = mass;
}

Vector2 Ball::getPosition() const
{
    return position;
}

Vector2 Ball::getVelocity() const
{
    return velocity;
}

float Ball::getRadius() const
{
    return radius;
}

float Ball::getMass() const
{
    return mass;
}

void Ball::setColor(Color color) {
    this->color = color;
}

void Ball::drawSelf() {
    DrawCircleV(position, radius, color);
}

float Ball::getKineticEnergy() const
{
    return 0.5f * mass * velocity.x * velocity.x;
}
