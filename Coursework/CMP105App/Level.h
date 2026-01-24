#pragma once

#include "Framework/BaseLevel.h"

class Level : BaseLevel{
public:
	enum class LastPressed { UP, DOWN, LEFT, RIGHT };
	Level(sf::RenderWindow& window, Input& input);
	~Level() override = default;

	void handleInput(float dt) override;
	void update(float dt);
	void render();
	void food();

private:
	// Default functions for rendering to the screen.

	// Default variables for level class.
	sf::CircleShape m_snake;
	sf::CircleShape m_eyes;
	sf::CircleShape m_eyes2;
	sf::CircleShape m_food;
	sf::RectangleShape m_bar;
	sf::RectangleShape m_prog;
	float m_speed = 200.f;
	int m_lastPressed;
	int m_score = 0;
	bool m_gameOver = false;
	float m_timer = 0;
	bool m_gameWon = false;
	int m_lives = 3;
};