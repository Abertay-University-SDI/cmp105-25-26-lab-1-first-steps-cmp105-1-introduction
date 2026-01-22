#include "Level.h"

Level::Level(sf::RenderWindow& hwnd, Input& in) :
	BaseLevel(hwnd, in)
{
	srand(time(0));    //GENUINE RANDOM;

	// initialise game objects
	m_snake.setRadius(10.f);
	m_snake.setFillColor(sf::Color::Yellow);		//ALPHA 
	m_snake.setPosition(m_startPosition);

	m_food.setRadius(5.f);
	m_food.setFillColor(sf::Color::Red);
	spawnFood();



}

// handle user input
void Level::handleInput(float dt)
{

	if (m_input.isKeyDown(sf::Keyboard::Scancode::W))
	{
		//std::cout << "W pressed" << std::endl;
		//m_snake.setPosition({ m_snake.getPosition().x, m_snake.getPosition().y - m_snakeSpeed * dt });
		m_direction = lastPressed::UP;
	}
	if (m_input.isKeyDown(sf::Keyboard::Scancode::A))
	{
		//std::cout << "A pressed" << std::endl;
		//m_snake.move({ -m_snakeSpeed * dt, 0 });
		m_direction = lastPressed::LEFT;
	}
	if (m_input.isKeyDown(sf::Keyboard::Scancode::S))
	{
		//std::cout << "S pressed" << std::endl;
		//m_snake.move({ 0, m_snakeSpeed * dt });
		m_direction = lastPressed::DOWN;
	}
	if (m_input.isKeyDown(sf::Keyboard::Scancode::D))
	{
		//std::cout << "D pressed" << std::endl;
		//m_snake.move({ m_snakeSpeed * dt, 0 });
		m_direction = lastPressed::RIGHT;
	}

}

// Update game objects
void Level::update(float dt)
{
	m_timePlaying += dt;
	m_startPosition = { m_window.getSize().x / 2.0f, m_window.getSize().y / 2.0f };    //so spawns in centre when resized

	if (m_failed == true)
	{
		return;
	}

	switch (m_direction)
	{
	case Level::lastPressed::UP:
		m_snake.move({ 0, -m_snakeSpeed * dt });
		break;
	case Level::lastPressed::DOWN:
		m_snake.move({ 0, m_snakeSpeed * dt });
		break;
	case Level::lastPressed::LEFT:
		m_snake.move({ -m_snakeSpeed * dt, 0 });
		break;
	case Level::lastPressed::RIGHT:
		m_snake.move({ m_snakeSpeed * dt, 0 });
		break;
	default:
		break;
	}


	//OUT OF BOUNDS
	if (m_snake.getPosition().x <0 || m_snake.getPosition().y < 0 ||
		m_snake.getPosition().x > m_window.getSize().x || m_snake.getPosition().y > m_window.getSize().y)
	{
		//m_snake.setPosition(m_startPosition);	
		m_failed = true;
		std::cout << std::endl;
		std::cout << "GAME OVER" << std::endl;
		std::cout << "points: " << m_points << std::endl;
		std::cout << "time elapsed: " << m_timePlaying << std::endl;




	}


	//COLLISIONS
	float xDistance = (m_snake.getPosition().x + m_snake.getRadius()) - (m_food.getPosition().x + m_food.getRadius());
	float yDistance = (m_snake.getPosition().y + m_snake.getRadius()) - (m_food.getPosition().y + m_food.getRadius());

	float distanceSQRD = (xDistance * xDistance) + (yDistance * yDistance);
	float sumRad = m_snake.getRadius() + m_food.getRadius();

	if (distanceSQRD < (sumRad * sumRad))
	{
		//COLLIDING
		m_points += 1;
		std::cout << "points: " << m_points << std::endl;
		spawnFood();
		m_snakeSpeed *= 1.1f;
	}


}

void Level::spawnFood()
{
	float x = rand() % m_window.getSize().x;
	float y = rand() % m_window.getSize().y;

	m_food.setPosition({ x,y });
}

// Render level
void Level::render()
{
	beginDraw();
	m_window.draw(m_snake);
	m_window.draw(m_food);
	endDraw();


}



