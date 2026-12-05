
#ifndef SFML_GAME_H
#define SFML_GAME_H

#include <SFML/Graphics.hpp>

class Game
{
public:
    Game(sf::RenderWindow& window);
    ~Game();

    bool init();
    void update(float dt);
    void render();

    void mouseButtonPressed(const sf::Event::MouseButtonPressed* event);
    void mouseButtonReleased(const sf::Event::MouseButtonReleased* event);
    void keyPressed(const sf::Event::KeyPressed* event);
    void keyReleased(const sf::Event::KeyReleased* event);

private:
    void newAnimal();
    void makeDecision(bool accepted);
    void dragSprite(sf::Sprite* sprite);

    sf::RenderWindow& window;

    sf::Texture* animals = new sf::Texture[3];
    sf::Texture* passports = new sf::Texture[3];

    sf::Sprite* character = nullptr;
    sf::Sprite* passport = nullptr;
    sf::Sprite* dragged = nullptr;

    sf::Texture acceptTexture;
    sf::Texture rejectTexture;

    sf::Sprite* acceptButton = nullptr;
    sf::Sprite* rejectButton = nullptr;

    sf::Font font;
    sf::Text* scoreText = nullptr;

    sf::Text* ageText = nullptr;
int passportAge = 0;

    sf::Texture background_texture;
    sf::Sprite background = sf::Sprite(background_texture);

    int score = 0;
    int strikes = 0;

    bool gameOver = false;
    bool buttonsShown = false;
    bool isDragging = false;
    bool should_accept = false;

    float slideProgress = 0.f;
};

#endif
