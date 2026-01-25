#include "Level.h"

Level::Level(sf::RenderWindow& hwnd, Input& in) :
	BaseLevel(hwnd, in)
{
	// initialise game objects
	m_snake.setRadius(15);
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

	float x = rand() % m_window.getSize().x / 3;
	m_bar.setPosition({ x, 0 });
	m_bar.setSize({ x ,15 });
	m_bar.setFillColor(sf::Color::Black);

	float xBar = m_window.getSize().x / 3;
	float yBar = m_window.getSize().y / 20;
	m_prog.setPosition({ xBar - 70, 5 });
	m_prog.setSize({ xBar + 140 ,yBar - 15 });
	m_prog.setFillColor(sf::Color::Green);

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
	if (m_score > 4) {
		m_gameWon = true;
		std::cout << "You Won the game!" << std::endl;
		std::cout << "It took you " << m_timer << " Seconds!";
		m_score = -10000;
		return;
	}
	sf::Vector2f pos = m_snake.getPosition();
	sf::Vector2u windowSize = m_window.getSize();
	float xDist = (pos.x + m_snake.getRadius()) - (m_food.getPosition().x + m_food.getRadius());
	float yDist = (pos.y + m_snake.getRadius()) - (m_food.getPosition().y + m_food.getRadius());
	float squaredDist = (xDist * xDist) + (yDist * yDist);
	float radius = (m_snake.getRadius() + m_food.getRadius() + 10);
	float xBar = windowSize.x / 3;
	float yBar = windowSize.y / 20;
	m_bar.setPosition({ xBar - 75, 0 });
	m_bar.setSize({ xBar + 150 ,yBar });
	switch (m_lastPressed) {
	case 0:
		m_snake.move({ 0, -(m_speed * dt) }); 
		m_eyes.setPosition({ m_snake.getPosition() });
		m_eyes2.setPosition({ m_snake.getPosition() }); 
		m_eyes.move({ 3,0 });
		m_eyes2.move({ 13,0 }); break;
	case 1:
		m_snake.move({ 0, (m_speed * dt) });
		m_eyes.setPosition({ m_snake.getPosition() });
		m_eyes2.setPosition({ m_snake.getPosition() });
		m_eyes.move({ 3,13 });
		m_eyes2.move({ 13,13 }); break;
		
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
		m_lives -= 1;
		if (m_lives <= 0) {
			m_gameOver = true;
			std::cout << "Game Over" << std::endl;
			std::cout << "You got " << m_score << " Points!" << std::endl;
			std::cout << "You took " << m_timer << " Seconds";
		}
		else {
			m_snake.setPosition({ windowSize.x * 0.5f, windowSize.y * 0.5f });
		}
	}
	if (pos.y > windowSize.y || pos.y < 0) {
		m_lives -= 1;
		if (m_lives <= 0) {
			m_gameOver = true;
			std::cout << "Game Over" << std::endl;
			std::cout << "You got " << m_score << " Points!" << std::endl;
			std::cout << "You took " << m_timer << " Seconds";
		}
		else {
			m_snake.setPosition({ windowSize.x * 0.5f, windowSize.y * 0.5f });
		}
	}

	if (squaredDist < radius) {
		food();
		m_speed += 10;
		m_score += 1;
	}
	m_timer += dt;
	m_prog.setSize({ xBar + 140 -(m_timer*8) ,yBar - 10});
	if (m_timer >= 50.75) {
		m_gameOver = true;
	}
	if (m_gameWon == true) {
		m_snake.setRadius(m_snake.getRadius() + 1);
		m_eyes.setFillColor(sf::Color::Transparent);
		m_eyes2.setFillColor(sf::Color::Transparent);
	}
}

// Render level
void Level::render()
{
	beginDraw();
	m_window.draw(m_bar);
	m_window.draw(m_prog);
	m_window.draw(m_food);
	m_window.draw(m_snake);
	m_window.draw(m_eyes);
	m_window.draw(m_eyes2);
	endDraw();
}

