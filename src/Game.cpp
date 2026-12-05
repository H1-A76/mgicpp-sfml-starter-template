
#include "Game.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  srand(time(NULL)); //seeds random number generator with the current time
}

Game::~Game()
{
delete [] animals;
delete [] passports;
delete character;
delete passport;
delete scoreText;
delete acceptButton;
delete rejectButton;
delete ageText;
}

// We call this once after the game class is instantiated
bool Game::init()
{
    if (!animals[0].loadFromFile("Data/Images/Critter Crossing/elephant.png"))
{
    std::cout << "Failed to load elephant.png\n";
    return false;
}

    if (!animals[1].loadFromFile("Data/Images/Critter Crossing/moose.png"))
{
    std::cout << "Failed to load moose.png\n";
    return false;
}

    if (!animals[2].loadFromFile("Data/Images/Critter Crossing/penguin.png"))
{
    std::cout << "Failed to load penguin.png\n";
    return false;
}

    if (!passports[0].loadFromFile("Data/Images/Critter Crossing/elephant passport.png"))
{
    std::cout << "Failed to load elephant passport.png\n";
    return false;
}

    if (!passports[1].loadFromFile("Data/Images/Critter Crossing/moose passport.png"))
{
    std::cout << "Failed to load moose passport.png\n";
    return false;
}

    if (!passports[2].loadFromFile("Data/Images/Critter Crossing/penguin passport.png"))
{
    std::cout << "Failed to load penguin passport.png\n";
    return false;
}
if (!acceptTexture.loadFromFile("Data/Images/Critter Crossing/accept button.png"))
{
    std::cout << "Failed to load accept button\n";
    return false;
}

if (!rejectTexture.loadFromFile("Data/Images/Critter Crossing/reject button.png"))
{
    std::cout << "Failed to load reject button\n";
    return false;
}

acceptButton = new sf::Sprite(acceptTexture);
rejectButton = new sf::Sprite(rejectTexture);

if (!font.openFromFile("Data/Fonts/OpenSans-Bold.ttf"))
{
    std::cout << "Failed to load font\n";
    return false;
}

scoreText = new sf::Text(font);
scoreText->setCharacterSize(30);
scoreText->setFillColor(sf::Color::White);
scoreText->setPosition({20.f, 20.f});

ageText = new sf::Text(font);
ageText->setCharacterSize(24);
ageText->setFillColor(sf::Color::Black);

    character = new sf::Sprite(animals[0]);
    passport = new sf::Sprite(passports[0]);

    newAnimal();

    return true;
}

// Update runs after event polling and before rendering
// use it for everything that needs to update between frames

void Game::update(float dt)
{
    if (isDragging)
    {
        dragSprite(passport);
		ageText->setPosition({passport->getPosition().x + passport->getGlobalBounds().size.x * 0.65f,passport->getPosition().y + passport->getGlobalBounds().size.y * 0.65f});
    }

    if (buttonsShown)
    {
        // Animate the buttons sliding in
        slideProgress += dt * 2.f;

        if (slideProgress > 1.f)
        {
            slideProgress = 1.f;
        }

        const float buttonY = 20.f;
        const float gap = 12.f;
        const float rightMargin = 20.f;

        float acceptWidth = acceptButton->getGlobalBounds().size.x;
        float rejectWidth = rejectButton->getGlobalBounds().size.x;

        float totalWidth = acceptWidth + gap + rejectWidth;

        float targetX = static_cast<float>(window.getSize().x)- totalWidth - rightMargin;

        float startX = static_cast<float>(window.getSize().x);

        float currentX = startX + (targetX - startX) * slideProgress;

        acceptButton->setPosition({currentX, buttonY});

        rejectButton->setPosition({currentX + acceptWidth + gap,buttonY});
    }
}


// Runs after update, use it to tell the window what to draw this frame
void Game::render()
{
    window.clear(sf::Color::Black);
	

    window.draw(*character);
    window.draw(*passport);
	window.draw(*ageText);
	window.draw(background);
	if (slideProgress > 0.f)
{
    window.draw(*acceptButton);
    window.draw(*rejectButton);
}

 scoreText->setString("Score: " + std::to_string(score) +"   Strikes: " + std::to_string(strikes));
 window.draw(*scoreText);
    window.display();
}

void Game::newAnimal()
{
    int animal_index = rand() % 3;
    int passport_index = rand() % 3;

    if (rand() % 100 < 80)
    {
        passportAge = rand() % 29 + 1;
    }
    else
    {
        passportAge = rand() % 71 + 30;
    }

    int ageLimit = 0;

    switch (passport_index)
    {
        case 0: // Elephant
            ageLimit = 70;
            break;

        case 1: // Moose
            ageLimit = 12;
            break;

        case 2: // Penguin
            ageLimit = 12;
            break;
    }


    should_accept = (animal_index == passport_index)
                    && (passportAge <= ageLimit);

    // Set character
    character->setTexture(animals[animal_index], true);
    character->setScale({1.8f, 1.8f});
    character->setPosition({
        window.getSize().x / 12.f,
        window.getSize().y / 12.f
    });

    // Set passport
    passport->setTexture(passports[passport_index], true);
    passport->setScale({0.6f, 0.6f});
    passport->setPosition({
        window.getSize().x / 2.f,
        window.getSize().y / 3.f
    });

    // Set age text
    ageText->setString("AGE: " + std::to_string(passportAge));

    // Centre age text on the passport
    sf::FloatRect passportBounds = passport->getGlobalBounds();
    sf::FloatRect textBounds = ageText->getLocalBounds();
	ageText->setPosition({passportBounds.position.x + passportBounds.size.x * 0.65f, passportBounds.position.y + passportBounds.size.y * 0.65f});
}


void Game::dragSprite(sf::Sprite* sprite)
{
	if(sprite != nullptr)
	{
		sf::Vector2i mousePos = sf::Mouse::getPosition(window);
		sf::Vector2f mousePosf = static_cast<sf::Vector2f>(mousePos);
		 sprite->setPosition(mousePosf);
	}
	else
	{
		std::cout << "No sprite to drag" << std::endl;
	}
}

//Called by event polling when a MouseButtonPressed event is found
void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
	// Event contains mouse position and which button was clicked

	// Don't need to extract position to a variable like this, this is just to show you it's a Vector2i
	sf::Vector2i position = event->position;

	// You can tell which button was pressed by comparing it to SFML's definitions of mouse buttons
	if (event->button == sf::Mouse::Button::Left)
{
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    sf::Vector2f mousePosf = static_cast<sf::Vector2f>(mousePos);

    if (buttonsShown && slideProgress >= 1.f && !gameOver)
    {
        if (acceptButton->getGlobalBounds().contains(mousePosf))
        {
            makeDecision(true);
            return;
        }

        if (rejectButton->getGlobalBounds().contains(mousePosf))
        {
            makeDecision(false);
            return;
        }
    }

    // Only drag the passport if you haven't clicked a button
    if (!gameOver && passport->getGlobalBounds().contains(mousePosf))
    {
        isDragging = true;
    }
}
	if (event->button == sf::Mouse::Button::Right)
{
	if(!buttonsShown)
	{
        buttonsShown = true;
	}
	else
	{
		buttonsShown = false;
	}
    
}
}

//Called by event polling when a MouseButtonReleased event is found
void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
	//Works the same as MouseButtonPressed
    if (event->button == sf::Mouse::Button::Left)
    {
        isDragging = false;
    }

}

// Called by event polling when a KeyPressed event is found
void Game::keyPressed(const sf::Event::KeyPressed* event)
{
	// You can tell which button was pressed by the scancode to SFML's definitions of keyboard keys
	if (event->scancode == sf::Keyboard::Scancode::W)
	{
		// W was pressed
	}

}

// Called by event polling when a KeyReleased event is found
void Game::keyReleased(const sf::Event::KeyReleased* event)
{
	// Works the same way as KeyPressed
	if (event->scancode == sf::Keyboard::Scancode::W)
	{
		// W was released
	}

}
void Game::makeDecision(bool accepted)
{
    if (gameOver)
        return;

    // Check whether the player's decision was correct
    if (accepted == should_accept)
    {
        score++;
        std::cout << "Correct! Score: " << score << std::endl;
    }
    else
    {
        strikes++;
        std::cout << "Wrong! Strikes: " << strikes << std::endl;
    }

    // Check if the player has reached 3 strikes
    if (strikes >= 3)
    {
        gameOver = true;
        std::cout << "GAME OVER! Final score: " << score << std::endl;
        return;
    }

    // Prepare the next animal
    buttonsShown = false;
    slideProgress = 0.f;
    newAnimal();
}


