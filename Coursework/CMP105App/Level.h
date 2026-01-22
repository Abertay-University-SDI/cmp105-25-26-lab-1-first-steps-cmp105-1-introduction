#pragma once

#include "Framework/BaseLevel.h"

class Level : BaseLevel{
public:
	Level(sf::RenderWindow& window, Input& input);
	~Level() override = default;

	void handleInput(float dt) override;
	void update(float dt);
	void render();
	void spawnFood();



private:
	// Default functions for rendering to the screen.

	// Default variables for level class.
	sf::CircleShape m_snake;
	float m_snakeSpeed = 200;
	bool m_failed = false;
	int m_points = 0;
	float m_timePlaying = 0.0f;

	enum class lastPressed { UP, DOWN, LEFT, RIGHT };
	lastPressed m_direction;

	sf::Vector2f m_startPosition = { m_window.getSize().x / 2.0f, m_window.getSize().y / 2.0f };   //so spawns in centre initially

	sf::CircleShape m_food;



};