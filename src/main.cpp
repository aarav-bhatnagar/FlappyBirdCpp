#include <iostream>
#include <SFML/Graphics.hpp>
#include <optional>

void centreOrigin(sf::Sprite & sprite) {
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.getCenter());
}

int main() {
    //Original size is 288 x 512. Scaled up (3*) for my higher resolution
    const unsigned int width = 864;
    const unsigned int height = 1536;

    sf::RenderWindow window(sf::VideoMode({ width, height }), "Flappy Bird", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    //------------------Background------------------
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("images/Background.jpg")) {
        return -1; //Exit from the file if it fails to load
    }

    sf::Sprite backgroundSprite(backgroundTexture);

    sf::Vector2u textureSize = backgroundTexture.getSize();
    backgroundSprite.setScale({
        static_cast<float>(width) / textureSize.x,
        static_cast<float>(height) / textureSize.y
    });

    //------------------Bird------------------
    sf::Texture birdTexture;
    if (!birdTexture.loadFromFile("images/Bird.png")) {
        return -1;
    }

    sf::Sprite birdSprite(birdTexture);

    // Get local bounds and set origin to the center
    centreOrigin(birdSprite);

    birdSprite.setScale({ 0.2f, 0.2f });

    //Set starting position
    birdSprite.setPosition({ width / 2.0f, height / 2.0f });

    //------------------Logo------------------
    bool logoVisible = true;

    sf::Texture logoTexture;
        if (!logoTexture.loadFromFile("images/Logo.png")) {
        return -1;
    }

    sf::Sprite logoSprite(logoTexture);

    centreOrigin(logoSprite);
    logoSprite.setScale({ 0.9f, 0.9f });
    logoSprite.setPosition({ width / 2.0f, 300 });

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
                }

            }
        }
        
        //Render
        window.clear(sf::Color::Blue);

        //Drawing
        window.draw(backgroundSprite);
        if (logoVisible == true) window.draw(logoSprite);
        window.draw(birdSprite);

        window.display();

    }

    return 0;
}