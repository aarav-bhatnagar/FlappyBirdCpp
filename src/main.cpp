#include <iostream>
#include <SFML/Graphics.hpp>
#include <optional>
#include <list>

void CentreOrigin(sf::Sprite & sprite) {
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.getCenter());
}

void AddPipes(std::list<std::pair<sf::Sprite, sf::Sprite>>& pipes,
              const sf::Texture& pipeTopTexture,
              const sf::Texture& pipeBottomTexture) {

    sf::Sprite pipeTopSprite(pipeTopTexture);
    sf::Sprite pipeBottomSprite(pipeBottomTexture);

    pipeTopSprite.setScale({ 1.5f, 1.5f });
    pipeBottomSprite.setScale({ 1.5f, 1.5f });

    pipeTopSprite.setPosition({ 800, -1200});
    pipeBottomSprite.setPosition({800, 1000});

    pipes.emplace_back(pipeTopSprite, pipeBottomSprite);
}

int main() {
    //------------------GAME SETTINGS------------------
    const float gravity = 4.5f;
    const float jumpHeight = 100;
    const float pipesFrequency = 300;
    const float movingSpeed = 2.2f;

    //Original size is 288 x 512. Scaled up (3*) for my higher resolution
    const unsigned int width = 864u;
    const unsigned int height = 1536u;

    sf::RenderWindow window(sf::VideoMode({ width, height }), "Flappy Bird", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    //------------------Background------------------
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("images/Background.jpg")) return -1;

    sf::Sprite backgroundSprite(backgroundTexture);

    sf::Vector2u textureSize = backgroundTexture.getSize();
    backgroundSprite.setScale({
        static_cast<float>(width) / textureSize.x,
        static_cast<float>(height) / textureSize.y
    });

    //------------------Bird------------------
    sf::Texture birdTexture;
    if (!birdTexture.loadFromFile("images/Bird.png")) return -1;

    sf::Sprite birdSprite(birdTexture);

    // Get local bounds and set origin to the center
    CentreOrigin(birdSprite);

    birdSprite.setScale({ 0.2f, 0.2f });

    //Set starting position
    sf::Vector2f pos = { width / 2.0f, height / 2.0f };

    //------------------Logo------------------
    bool logoVisible = true;

    sf::Texture logoTexture;
    if (!logoTexture.loadFromFile("images/Logo.png")) return -1;

    sf::Sprite logoSprite(logoTexture);

    CentreOrigin(logoSprite);
    logoSprite.setScale({ 0.9f, 0.9f });
    logoSprite.setPosition({ width / 2.0f, 300 });

    //------------------Score------------------
    int scoreVisible = false;
    int score = 0;
    sf::Font font;
    if (!font.openFromFile("fonts/ROGFonts-Regular.otf")) return -1;

    sf::Text scoreText(font, "score: 0", 50);
    scoreText.setPosition({ 10, 10 });

    //------------------Pipes------------------
    int frameCounter = 0;
    sf::Texture pipeTopTexture;
    if (!pipeTopTexture.loadFromFile("images/PipeTop.png")) return -1;

    sf::Texture pipeBottomTexture;
    if (!pipeBottomTexture.loadFromFile("images/PipeBottom.png")) return -1;

    //Initialise pipes list with one set of pipes
    std::list<std::pair<sf::Sprite, sf::Sprite>> pipes;
    AddPipes(pipes, pipeTopTexture, pipeBottomTexture);

    //------------------MAIN LOOP------------------
    while (window.isOpen()) {
        //Input logic
        while (const std::optional event = window.pollEvent()) {
            //Closing window
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                } else if (key->code == sf::Keyboard::Key::Space) {
                    logoVisible = false;
                    scoreVisible = true;
                    
                    //Jump
                    pos.y -= jumpHeight;
                }
            }
        }

        //Gravity
        birdSprite.setPosition(pos);
        pos.y += gravity;

        //Move pipes
        for (auto& [top, bottom] : pipes) {
            top.move({ -movingSpeed, 0 });
            bottom.move({ -movingSpeed, 0 });
        }

        //Spawn new pipes
        if (frameCounter > pipesFrequency) {
            frameCounter = 0;
            AddPipes(pipes, pipeTopTexture, pipeBottomTexture);
        } else {
            frameCounter += 1;
        }

        //Render
        window.clear(sf::Color::Blue);

        //Drawing
        window.draw(backgroundSprite);
        
        for (auto& [top, bottom] : pipes) {
            window.draw(top);
            window.draw(bottom);
        }

        if (logoVisible == true) window.draw(logoSprite);

        window.draw(birdSprite);

        if (scoreVisible) window.draw(scoreText);


        //Show
        window.display();

    }

    return 0;
}