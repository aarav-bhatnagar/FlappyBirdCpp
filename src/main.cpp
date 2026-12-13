#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/System/Exception.hpp>
#include <optional>
#include <list>
#include <cstdlib>
#include <ctime>
#include <string>

//------------------GAME SETTINGS------------------
namespace Settings {
    const float gravity = 4.5f;
    const float jumpHeight = 100;
    const int pipesFrequency = 250;
    const float movingSpeed = 2.2f;

    //Pipes
    const float pipeScale = 1.5f;
    const float pipeSpawnX = 800;
    const int pipeMinHeight = -1500;
    const int pipeMaxHeight = -800;
    const float pipeGap = 2200;

    //Original size is 288 x 512. Scaled up (3*) for my higher resolution
    const unsigned int width = 864u;
    const unsigned int height = 1536u;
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
          font("fonts/ROGFonts-Regular.otf"),
          backgroundSprite(backgroundTexture),
          birdSprite(birdTexture),
          logoSprite(logoTexture),
          scoreText(font, "score: 0", 50),
          pos({ Settings::width / 2.0f, Settings::height / 2.0f })
    {
        window.setFramerateLimit(60);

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
        scoreText.setPosition({ 150, 20 });
    }

    void run() {
        while (window.isOpen()) {
            handleEvents();
            update();
            draw();
        }
    }

private:
    void reset() {
        pos = { Settings::width / 2.0f, Settings::height / 2.0f };
        birdSprite.setPosition(pos);
        pipes.clear();
        score = 0;
        frameCounter = Settings::pipesFrequency;
        scoreText.setPosition({ 150, 20 });
        state = State::Waiting;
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
                    if (state == State::Waiting) {
                        state = State::Playing;
                    } else if (state == State::Playing) {
                        //Jump
                        pos.y -= Settings::jumpHeight;
                    } else {
                        //Game over
                        reset();
                    }
                }
            }
        }
    }

    void update() {
        if (state != State::Playing) return;

        //Gravity
        pos.y += Settings::gravity;
        birdSprite.setPosition(pos);

        //Move pipes
        for (auto& [top, bottom] : pipes) {
            float prevPos = top.getPosition().x;

            top.move({ -Settings::movingSpeed, 0 });
            bottom.move({ -Settings::movingSpeed, 0 });

            float newPos = top.getPosition().x;
            float centreLine = Settings::width / 2.0f;

            if (prevPos >= centreLine && newPos < centreLine) {
                score += 1;
                scoreText.setString("score: " + std::to_string(score));
            }
            
        }

        //Remove pipes that have gone off screen
        if (!pipes.empty()) {
            sf::FloatRect bounds = pipes.front().first.getGlobalBounds();
            if (bounds.position.x + bounds.size.x < 0) pipes.pop_front();
        }

        //Spawn new pipes
        if (frameCounter > Settings::pipesFrequency) {
            frameCounter = 0;
            AddPipes();
        } else {
            frameCounter += 1;
        }

        //Check hit ceiling or floor
        if (pos.y < 0 || pos.y > Settings::height) {
            state = State::GameOver;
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
            sf::Text gameOverText(font, "Game Over", 100);
            CentreOrigin(gameOverText);
            gameOverText.setPosition({ Settings::width / 2.0f, 300 });
            scoreText.setPosition({ Settings::width / 2.0f, 550 });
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

    //Pipes
    std::list<std::pair<sf::Sprite, sf::Sprite>> pipes;

    //State
    sf::Vector2f pos;
    int score = 0;
    int frameCounter = Settings::pipesFrequency;
    enum class State { Waiting, Playing, GameOver };
    State state = State::Waiting;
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