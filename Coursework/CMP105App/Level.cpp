#include "Level.h"

Level::Level(sf::RenderWindow& hwnd, Input& in) :
	BaseLevel(hwnd, in)
{
	// initialise game objects
	m_snake.setRadius(10);
	m_snake.setFillColor(sf::Color::Magenta);
	m_snake.setPosition({ 300,300 });
}

// handle user input
void Level::handleInput(float dt)
{
	if (m_input.isKeyDown(sf::Keyboard::Scancode::D)) {
		m_lastPressed = 3;
	}

	if (m_input.isKeyDown(sf::Keyboard::Scancode::S)) {
		m_lastPressed = 1;
	}

	if (m_input.isKeyDown(sf::Keyboard::Scancode::A)) {
		m_lastPressed = 2;
	}

	if (m_input.isKeyDown(sf::Keyboard::Scancode::W)) {
		m_lastPressed = 0;
	}

}

// Update game objects
void Level::update(float dt)
{
	sf::Vector2f pos = m_snake.getPosition();
	sf::Vector2u windowSize = m_window.getSize();
	switch (m_lastPressed) {
	case 0:
		m_snake.move({ 0, -(m_speed * dt) }); break;
	case 1:
		m_snake.move({ 0, (m_speed * dt) }); break;
	case 2:
		m_snake.move({ -(m_speed * dt), 0 }); break;
	case 3:
		m_snake.move({ (m_speed * dt), 0 }); break;

	}

	if (pos.x > windowSize.x || pos.x < 0) {
		m_snake.setPosition({ windowSize.x * 0.5f, windowSize.y * 0.5f });
	}
	if (pos.y > windowSize.y || pos.y < 0) {
		m_snake.setPosition({ windowSize.x * 0.5f, windowSize.y * 0.5f });
	}
}

// Render level
void Level::render()
{
	beginDraw();
	m_window.draw(m_snake);
	endDraw();
}

