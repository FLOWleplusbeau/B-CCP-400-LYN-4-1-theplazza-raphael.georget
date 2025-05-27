/*
** EPITECH PROJECT, 2025
** The Plaza
** File description:
** Window
*/

#include "Window.hpp"

namespace gui {
    Window::Window(int m, int n, int t) : AReception(m, n, t)
    {
        _win.create(sf::VideoMode(1024, 768), "Plazza");
        _win.setFramerateLimit(60);
        if (!_font.loadFromFile("resources/arial.ttf")) {
            throw std::runtime_error("Could not load font");
        }

        _pizzaTypes = {
            {Regina, "Regina"},
            {Margarita, "Margarita"},
            {Americana, "Americana"},
            {Fantasia, "Fantasia"}
        };

        _pizzaSizes = {
            {S, "S"},
            {M, "M"},
            {L, "L"},
            {XL, "XL"},
            {XXL, "XXL"}
        };
        _currentPizza = Regina;
        _currentSize = S;
        _quantityStr = "1";
        _isQuantitySelected = false;
        initGUI();
    }

    void Window::initGUI() {
        _pizzaTypeTitle.setFont(_font);
        _pizzaTypeTitle.setString("Pizza Type:");
        _pizzaTypeTitle.setCharacterSize(24);
        _pizzaTypeTitle.setFillColor(sf::Color::Black);
        _pizzaTypeTitle.setPosition(50, 20);
        float xPos = 50;
        float yPos = 60;
        for (const auto& pizzaType : _pizzaTypes) {
            Button button;
            button.shape.setSize(sf::Vector2f(100, 30));
            button.shape.setPosition(xPos, yPos);
            button.shape.setOutlineThickness(1);
            button.shape.setOutlineColor(sf::Color::Black);
            button.text.setFont(_font);
            button.text.setString(pizzaType.second);
            button.text.setCharacterSize(14);
            button.text.setFillColor(sf::Color::Black);

            sf::FloatRect textBounds = button.text.getLocalBounds();
            button.text.setPosition(
                xPos + (100 - textBounds.width) / 2.0f,
                yPos + (30 - textBounds.height) / 2.0f - 3.0f
            );

            button.selected = (pizzaType.first == _currentPizza);
            if (button.selected) {
                button.shape.setFillColor(sf::Color(100, 200, 100));
            } else {
                button.shape.setFillColor(sf::Color(220, 220, 220));
            }
            _pizzaButtons.push_back(button);
            xPos += 110;
        }
        _sizeTitle.setFont(_font);
        _sizeTitle.setString("Pizza Size:");
        _sizeTitle.setCharacterSize(24);
        _sizeTitle.setFillColor(sf::Color::Black);
        _sizeTitle.setPosition(50, 110);
        xPos = 50;
        yPos = 150;
        for (const auto& sizeType : _pizzaSizes) {
            Button button;
            button.shape.setSize(sf::Vector2f(50, 30));
            button.shape.setPosition(xPos, yPos);
            button.shape.setOutlineThickness(1);
            button.shape.setOutlineColor(sf::Color::Black);
            button.text.setFont(_font);
            button.text.setString(sizeType.second);
            button.text.setCharacterSize(14);
            button.text.setFillColor(sf::Color::Black);
            sf::FloatRect textBounds = button.text.getLocalBounds();
            button.text.setPosition(
                xPos + (50 - textBounds.width) / 2.0f,
                yPos + (30 - textBounds.height) / 2.0f - 3.0f
            );
            button.selected = (sizeType.first == _currentSize);
            if (button.selected) {
                button.shape.setFillColor(sf::Color(100, 200, 100));
            } else {
                button.shape.setFillColor(sf::Color(220, 220, 220));
            }
            _sizeButtons.push_back(button);
            xPos += 60;
        }
        _quantityBox.setSize(sf::Vector2f(80, 25));
        _quantityBox.setPosition(50, 210);
        _quantityBox.setFillColor(sf::Color::White);
        _quantityBox.setOutlineColor(sf::Color::Black);
        _quantityBox.setOutlineThickness(1);

        _quantityText.setFont(_font);
        _quantityText.setCharacterSize(16);
        _quantityText.setPosition(50, 190);
        _quantityText.setString("Quantity: " + _quantityStr);
        _quantityText.setFillColor(sf::Color::Black);

        _submitButton.setSize(sf::Vector2f(120, 30));
        _submitButton.setPosition(50, 250);
        _submitButton.setFillColor(sf::Color(100, 200, 100));

        _submitText.setFont(_font);
        _submitText.setString("Submit Order");
        _submitText.setCharacterSize(14);
        _submitText.setFillColor(sf::Color::Black);

        sf::FloatRect submitTextBounds = _submitText.getLocalBounds();
        _submitText.setPosition(
            50 + (120 - submitTextBounds.width) / 2.0f,
            250 + (30 - submitTextBounds.height) / 2.0f - 3.0f
        );

        _console.setSize(sf::Vector2f(500, 550));
        _console.setPosition(500, 50);
        _console.setFillColor(sf::Color(30, 30, 30));

        _consoleText.setFont(_font);
        _consoleText.setCharacterSize(16);
        _consoleText.setPosition(510, 60);
        _consoleText.setFillColor(sf::Color::Green);
    }

    void Window::updateButtonStates()
    {
        for (size_t i = 0; i < _pizzaButtons.size(); i++) {
            auto it = _pizzaTypes.begin();
            std::advance(it, i);
            bool selected = (it->first == _currentPizza);
            _pizzaButtons[i].selected = selected;
            _pizzaButtons[i].shape.setFillColor(selected ? sf::Color(100, 200, 100) : sf::Color(220, 220, 220));
        }

        for (size_t i = 0; i < _sizeButtons.size(); i++) {
            auto it = _pizzaSizes.begin();
            std::advance(it, i);
            bool selected = (it->first == _currentSize);
            _sizeButtons[i].selected = selected;
            _sizeButtons[i].shape.setFillColor(selected ? sf::Color(100, 200, 100) : sf::Color(220, 220, 220));
        }
    }

 void Window::handleEvents()
{
    sf::Event event;
    while (_win.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            _win.close();
        if (event.type == sf::Event::MouseButtonPressed) {
            sf::Vector2f mousePos = _win.mapPixelToCoords(sf::Mouse::getPosition(_win));
            for (size_t i = 0; i < _pizzaButtons.size(); i++) {
                if (_pizzaButtons[i].shape.getGlobalBounds().contains(mousePos)) {
                    auto it = _pizzaTypes.begin();
                    std::advance(it, i);
                    _currentPizza = it->first;
                    updateButtonStates();
                    break;
                }
            }
            for (size_t i = 0; i < _sizeButtons.size(); i++) {
                if (_sizeButtons[i].shape.getGlobalBounds().contains(mousePos)) {
                    auto it = _pizzaSizes.begin();
                    std::advance(it, i);
                    _currentSize = it->first;
                    updateButtonStates();
                    break;
                }
            }
            if (_quantityBox.getGlobalBounds().contains(mousePos)) {
                _isQuantitySelected = true;
                _quantityBox.setOutlineColor(sf::Color::Blue);
            } else {
                _isQuantitySelected = false;
                _quantityBox.setOutlineColor(sf::Color::Black);
            }
            if (_submitButton.getGlobalBounds().contains(mousePos)) {
                handleSubmitButton();
            }
        }
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Return && !_isQuantitySelected) {
                handleSubmitButton();
            }
        }
        if (_isQuantitySelected && event.type == sf::Event::TextEntered) {
            if (event.text.unicode == '\b' && !_quantityStr.empty()) {
                _quantityStr.pop_back();
            } else if (event.text.unicode >= '0' && event.text.unicode <= '9') {
                _quantityStr += static_cast<char>(event.text.unicode);
            }
            _quantityText.setString("Quantity: " + _quantityStr);
        }
    }
}

    void Window::handleSubmitButton()
    {
        std::stringstream ss;
        ss << _pizzaTypes[_currentPizza] << " "
           << _pizzaSizes[_currentSize] << " x"
           << _quantityStr;
        takeCommand(ss.str());
        _logLines.push_back("> New order: " + ss.str());
        if (_logLines.size() > 15)
            _logLines.erase(_logLines.begin());
        std::string consoleContent;
        for (const auto& line : _logLines)
            consoleContent += line + "\n";
        _consoleText.setString(consoleContent);
    }

    void Window::draw()
    {
        _win.clear(sf::Color(240, 240, 240));
        _win.draw(_pizzaTypeTitle);
        for (const auto& button : _pizzaButtons) {
            _win.draw(button.shape);
            _win.draw(button.text);
        }
        _win.draw(_sizeTitle);
        for (const auto& button : _sizeButtons) {
            _win.draw(button.shape);
            _win.draw(button.text);
        }
        _win.draw(_quantityBox);
        _win.draw(_quantityText);
        _win.draw(_submitButton);
        _win.draw(_submitText);
        _win.draw(_console);
        _win.draw(_consoleText);
        _win.display();
    }

    void Window::run()
    {
        while (_win.isOpen() && _running) {
            handleEvents();
            draw();
        }
    }

    Window::~Window()
    {
        if (_win.isOpen())
            _win.close();
    }

    void Window::addLogLine(const std::string& line) {
        _logLines.push_back(line);
        if (_logLines.size() > 15)
            _logLines.erase(_logLines.begin());
        std::string consoleText;
        for (const auto& logLine : _logLines) {
            consoleText += logLine + "\n";
        }
        _consoleText.setString(consoleText);
    }
}
