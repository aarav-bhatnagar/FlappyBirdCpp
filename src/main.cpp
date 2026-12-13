#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/System/Exception.hpp>
#include <optional>
#include <list>
#include <cstdlib>
#include <ctime>
#include <string>
#include <cmath>
#include <algorithm>

//------------------GAME SETTINGS------------------
namespace Settings {
    const float acceleration = 2700;
    const float terminalVelocity = 1300;
    const float jumpVelocity = 700;
    const float pipeSpawnInterval = 4.2f;   // seconds between pipe spawns
    const float movingSpeed = 120.0f;       // pixels per second

    //Rotation settings
    const float thetaMin = -20;
    const float thetaMax = 70;
    const float k = thetaMax / terminalVelocity;
    const float lambda = 5;

    //Pipes
    const float pipeScale = 1.5f;
    const float pipeSpawnX = 800;
    const int pipeMinHeight = -1500;
    const int pipeMaxHeight = -800;
    const float pipeGap = 2230;

    //Original size is 288 x 512. Scaled up (3*) for my higher resolution
    const unsigned int width = 864u;
    const unsigned int height = 1536u;

    //Opening menu
    const float bobAmplitude = 50.0f;   // pixels
    const float bobSpeed = 4.0f;        // radians per second

    const float restartDelay = 0.8f;  
}

template <typename T>
void CentreOrigin(T& obj) {
    sf::FloatRect bounds = obj.getLocalBounds();
    obj.setOrigin(bounds.getCenter());
}

class Game {
public:
    Game()
        : window(sf::VideoMode({ Settings::width, Settings::height }), "Flappy Bird",
                 sf::Style::Titlebar | sf::Style::Close),
          backgroundTexture("images/Background.jpg"),
          birdTexture("images/Bird.png"),
          logoTexture("images/Logo.png"),
          pipeTopTexture("images/PipeTop.png"),
          pipeBottomTexture("images/PipeBottom.png"),
          font("fonts/04B_19__.TTF"),
          backgroundSprite(backgroundTexture),
          birdSprite(birdTexture),
          logoSprite(logoTexture),
          scoreText(font, "score: 0", 50),
          gameOverText(font, "Game Over", 100),
          pos({ Settings::width / 2.0f, Settings::height / 2.0f })
    {
        window.setFramerateLimit(60);
        window.setKeyRepeatEnabled(false);

        //------------------Background------------------
        sf::Vector2u textureSize = backgroundTexture.getSize();
        backgroundSprite.setScale({
            static_cast<float>(Settings::width) / textureSize.x,
            static_cast<float>(Settings::height) / textureSize.y
        });

        //------------------Bird------------------
        CentreOrigin(birdSprite);
        birdSprite.setScale({ 0.2f, 0.2f });
        birdSprite.setPosition(pos);

        //------------------Logo------------------
        CentreOrigin(logoSprite);
        logoSprite.setScale({ 0.9f, 0.9f });
        logoSprite.setPosition({ Settings::width / 2.0f, 300 });

        //------------------Score------------------
        CentreOrigin(scoreText);
        scoreText.setPosition({ 115, 30 });

        //------------------Game over------------------
        CentreOrigin(gameOverText);
        gameOverText.setPosition({ Settings::width / 2.0f, 300 });
    }

    void run() {
        sf::Clock clock;
        while (window.isOpen()) {
            float dt = clock.restart().asSeconds();
            dt = std::min(dt, 0.05f);
            handleEvents();
            update(dt);
            draw();
        }
    }

private:
    void reset() {
        pos = { Settings::width / 2.0f, Settings::height / 2.0f };
        birdSprite.setPosition(pos);

        velocity = 0;
        angle = 0;
        birdSprite.setRotation(sf::degrees(angle));

        pipes.clear();
        score = 0;
        updateScoreText();
        scoreText.setPosition({ 115, 30 });

        spawnTimer = Settings::pipeSpawnInterval;
        bobTime = 0;
        state = State::Waiting;
    }

    void gameOver() {
        state = State::GameOver;
        scoreText.setPosition({ Settings::width / 2.0f, 550 });
        gameOverTimer = 0;
    }

    void updateScoreText() {
        scoreText.setString("score: " + std::to_string(score));
        CentreOrigin(scoreText);
    }

    void Flap() {
        if (state == State::Waiting) {
            state = State::Playing;
        } else if (state == State::Playing) {
            //Jump
            velocity = -Settings::jumpVelocity;
        } else if (gameOverTimer >= Settings::restartDelay) {
            //Game over
            reset();
        }
    }

    void handleEvents() {
        while (const std::optional event = window.pollEvent()) {
            //Closing window
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                } else if (key->code == sf::Keyboard::Key::Space) {
                    Flap();
                }
            } else if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left) {
                    Flap();
                }
            }
        }
    }

    void update(float dt) {
        if (state == State::Waiting) {
            bobTime += dt;
            pos.y = Settings::height / 2.0f + Settings::bobAmplitude * std::sin(Settings::bobSpeed * bobTime);
            birdSprite.setPosition(pos);
            return;
        }

        if (state == State::GameOver) {
            gameOverTimer += dt;
            return;
        }
        
        //State must be playing

        //Gravity (velocity first, then position)
        velocity += Settings::acceleration * dt;
        velocity = std::min(velocity, Settings::terminalVelocity);
        pos.y += velocity * dt;

        //Rotation
        float angleTarget = std::clamp(Settings::k * velocity, Settings::thetaMin, Settings::thetaMax);
        angle += (angleTarget - angle) * (1 - std::exp(-Settings::lambda * dt));

        birdSprite.setPosition(pos);
        birdSprite.setRotation(sf::degrees(angle));

        //Hitbox (ignores rotation)
        sf::Vector2f localSize = birdSprite.getLocalBounds().size;
        sf::Vector2f scale     = birdSprite.getScale();
        sf::Vector2f size      = { localSize.x * scale.x, localSize.y * scale.y };

        const float shrink = 0.7f;
        sf::Vector2f boxSize = size * shrink;

        sf::FloatRect birdBox(pos - boxSize / 2.f, boxSize);

        //Move pipes
        const float centreLine = Settings::width / 2.0f;
        for (auto& [top, bottom] : pipes) {
            sf::FloatRect prevBounds = top.getGlobalBounds();
            float prevRight = prevBounds.position.x + prevBounds.size.x;

            top.move({ -Settings::movingSpeed * dt, 0 });
            bottom.move({ -Settings::movingSpeed * dt, 0 });

            sf::FloatRect newBounds = top.getGlobalBounds();
            float newRight = newBounds.position.x + newBounds.size.x;

            //Score once the bird has fully passed the pipe
            if (prevRight >= centreLine && newRight < centreLine) {
                score += 1;
                updateScoreText();
            }

            //Collision
            if (birdBox.findIntersection(top.getGlobalBounds()) || birdBox.findIntersection(bottom.getGlobalBounds())) {
                gameOver();
                return;
            }
        }

        //Remove pipes that have gone off screen
        if (!pipes.empty()) {
            sf::FloatRect bounds = pipes.front().first.getGlobalBounds();
            if (bounds.position.x + bounds.size.x < 0) pipes.pop_front();
        }

        //Spawn new pipes
        spawnTimer += dt;
        if (spawnTimer >= Settings::pipeSpawnInterval) {
            spawnTimer = 0;
            AddPipes();
        }

        //Check hit ceiling or floor
        if (pos.y < 0 || pos.y > Settings::height) {
            gameOver();
        }
    }

    void draw() {
        window.clear(sf::Color::Blue);

        window.draw(backgroundSprite);

        for (auto& [top, bottom] : pipes) {
            window.draw(top);
            window.draw(bottom);
        }

        window.draw(birdSprite);

        if (state == State::GameOver) {
            window.draw(gameOverText);
            window.draw(scoreText);
        } else if (state == State::Playing) {
            window.draw(scoreText);
        } else {
            window.draw(logoSprite);
        }

        window.display();
    }

    void AddPipes() {
        sf::Sprite pipeTopSprite(pipeTopTexture);
        sf::Sprite pipeBottomSprite(pipeBottomTexture);

        pipeTopSprite.setScale({ Settings::pipeScale, Settings::pipeScale });
        pipeBottomSprite.setScale({ Settings::pipeScale, Settings::pipeScale });

        //Random number
        int min = Settings::pipeMinHeight;
        int max = Settings::pipeMaxHeight;
        float pipeHeight = static_cast<float>((std::rand() % (max - min + 1)) + min);

        pipeTopSprite.setPosition({ Settings::pipeSpawnX, pipeHeight });
        pipeBottomSprite.setPosition({ Settings::pipeSpawnX, pipeHeight + Settings::pipeGap });

        pipes.emplace_back(pipeTopSprite, pipeBottomSprite);
    }

    //Window
    sf::RenderWindow window;

    //Textures and font (must be declared before the sprites that use them)
    sf::Texture backgroundTexture;
    sf::Texture birdTexture;
    sf::Texture logoTexture;
    sf::Texture pipeTopTexture;
    sf::Texture pipeBottomTexture;
    sf::Font font;

    //Sprites and text
    sf::Sprite backgroundSprite;
    sf::Sprite birdSprite;
    sf::Sprite logoSprite;
    sf::Text scoreText;
    sf::Text gameOverText;

    //Pipes
    std::list<std::pair<sf::Sprite, sf::Sprite>> pipes;

    //State
    float velocity = 0;
    float angle = 0;
    sf::Vector2f pos;
    int score = 0;
    float spawnTimer = Settings::pipeSpawnInterval;
    enum class State { Waiting, Playing, GameOver };
    State state = State::Waiting;
    float bobTime = 0;
    float gameOverTimer = 0;
};

int main() {
    //seed the random number generator
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    try {
        Game game;
        game.run();
    } catch (const sf::Exception& e) {
        std::cerr << e.what() << '\n';
        return -1;
    }

    return 0;
}