#include "Level.h"

Level::Level(sf::RenderWindow& hwnd, Input& in) :
	BaseLevel(hwnd, in)
{
	// initialise game objects
	m_snake.setRadius(10);
	m_snake.setFillColor(sf::Color::Magenta);
	m_snake.setPosition({ 300,300 });

	m_food.setRadius(5);
	m_food.setFillColor(sf::Color::Red);
	food();

	m_eyes.setRadius(2);
	m_eyes.setFillColor(sf::Color::White);

	m_eyes2.setRadius(2);
	m_eyes2.setFillColor(sf::Color::White);
	m_eyes.setPosition({ m_snake.getPosition() });
	m_eyes2.setPosition({ m_snake.getPosition() });
	m_eyes.move({ 3, 0 });
	m_eyes2.move({ 13, 0 });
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

void Level::food() {
	float x = rand() % m_window.getSize().x;
	float y = rand() % m_window.getSize().y;
	m_food.setPosition({x,y});
}

// Update game objects
void Level::update(float dt)
{
	if (m_gameOver == true) {
		return;
	}
	sf::Vector2f pos = m_snake.getPosition();
	sf::Vector2u windowSize = m_window.getSize();
	float xDist = (pos.x + m_snake.getRadius()) - (m_food.getPosition().x + m_food.getRadius());
	float yDist = (pos.y + m_snake.getRadius()) - (m_food.getPosition().y + m_food.getRadius());
	float squaredDist = (xDist * xDist) + (yDist * yDist);
	float radius = (m_snake.getRadius() + m_food.getRadius() + 10);
	switch (m_lastPressed) {
	case 0:
		m_snake.move({ 0, -(m_speed * dt) }); 
		m_eyes.setPosition({ m_snake.getPosition() });
		m_eyes2.setPosition({ m_snake.getPosition() }); 
		m_eyes.move({ 0,0 });
		m_eyes2.move({ 15,0 }); break;
	case 1:
		m_snake.move({ 0, (m_speed * dt) });
		m_eyes.setPosition({ m_snake.getPosition() });
		m_eyes2.setPosition({ m_snake.getPosition() });
		m_eyes.move({ 0,15 });
		m_eyes2.move({ 15,15 }); break;
		
	case 2:
		m_snake.move({ -(m_speed * dt), 0 });
		m_eyes.setPosition({ m_snake.getPosition() });
		m_eyes2.setPosition({ m_snake.getPosition() });
		m_eyes.move({ 0,13 });
		m_eyes2.move({ 0, 5 }); break;
	case 3:
		m_snake.move({ (m_speed * dt), 0 }); 
		m_eyes.setPosition({ m_snake.getPosition()});
		m_eyes2.setPosition({ m_snake.getPosition() });
		m_eyes.move({ 13, 13 });
		m_eyes2.move({ 13,5 }); break;

	}
	if (pos.x > windowSize.x || pos.x < 0) {
		m_gameOver = true;
		std::cout << "Game Over" << std::endl;
		std::cout << "You got " << m_score << " Points!" << std::endl;
		std::cout << "You took " << m_timer << " Seconds";
	}
	if (pos.y > windowSize.y || pos.y < 0) {
		m_gameOver = true;
		std::cout << "Game Over" << std::endl;
		std::cout << "You got " << m_score << " Points!" << std::endl;
		std::cout << "You took " << m_timer << " Seconds";

	}

	if (squaredDist < radius) {
		food();
		m_speed += 10;
		m_score += 1;
	}
	m_timer += dt;
}

// Render level
void Level::render()
{
	beginDraw();
	m_window.draw(m_food);
	m_window.draw(m_snake);
	m_window.draw(m_eyes);
	m_window.draw(m_eyes2);
	endDraw();
}

