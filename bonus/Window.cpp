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

    void Window::initGUI()
    {
        _pizzaSlider.setSize(sf::Vector2f(300, 30));
        _pizzaSlider.setPosition(50, 50);
        _pizzaSlider.setFillColor(sf::Color::White);
        _pizzaSlider.setOutlineColor(sf::Color::Black);
        _pizzaSlider.setOutlineThickness(2);

        _pizzaText.setFont(_font);
        _pizzaText.setCharacterSize(20);
        _pizzaText.setPosition(50, 20);

        _sizeSlider.setSize(sf::Vector2f(200, 30));
        _sizeSlider.setPosition(50, 130);
        _sizeSlider.setFillColor(sf::Color::White);
        _sizeSlider.setOutlineColor(sf::Color::Black);
        _sizeSlider.setOutlineThickness(2);
        
        _sizeText.setFont(_font);
        _sizeText.setCharacterSize(20);
        _sizeText.setPosition(50, 100);

        _quantityBox.setSize(sf::Vector2f(100, 30));
        _quantityBox.setPosition(50, 210);
        _quantityBox.setFillColor(sf::Color::White);
        _quantityBox.setOutlineColor(sf::Color::Black);
        _quantityBox.setOutlineThickness(2);
        
        _quantityText.setFont(_font);
        _quantityText.setCharacterSize(20);
        _quantityText.setPosition(50, 180);
        _quantityText.setString("Quantity: " + _quantityStr);

        _submitButton.setSize(sf::Vector2f(150, 40));
        _submitButton.setPosition(50, 280);
        _submitButton.setFillColor(sf::Color(100, 200, 100));
        
        _submitText.setFont(_font);
        _submitText.setString("Submit Order");
        _submitText.setCharacterSize(20);
        _submitText.setPosition(70, 290);

        _console.setSize(sf::Vector2f(400, 500));
        _console.setPosition(400, 50);
        _console.setFillColor(sf::Color(30, 30, 30));
        
        _consoleText.setFont(_font);
        _consoleText.setCharacterSize(16);
        _consoleText.setPosition(410, 60);
        _consoleText.setFillColor(sf::Color::Green);
        
        updateSliderText();
    }

    void Window::updateSliderText()
    {
        _pizzaText.setString("Pizza Type: " + _pizzaTypes[_currentPizza]);
        _sizeText.setString("Size: " + _pizzaSizes[_currentSize]);
    }

    void Window::handleEvents()
    {
        sf::Event event;
        while (_win.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                _win.close();
                
            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(_win);
                if (_pizzaSlider.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                    float ratio = (mousePos.x - _pizzaSlider.getPosition().x) / _pizzaSlider.getSize().x;
                    int index = static_cast<int>(ratio * _pizzaTypes.size());
                    auto it = _pizzaTypes.begin();
                    std::advance(it, index % _pizzaTypes.size());
                    _currentPizza = it->first;
                    updateSliderText();
                }
                if (_sizeSlider.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                    float ratio = (mousePos.x - _sizeSlider.getPosition().x) / _sizeSlider.getSize().x;
                    int index = static_cast<int>(ratio * _pizzaSizes.size());
                    auto it = _pizzaSizes.begin();
                    std::advance(it, index % _pizzaSizes.size());
                    _currentSize = it->first;
                    updateSliderText();
                }
                if (_quantityBox.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                    _isQuantitySelected = true;
                    _quantityBox.setOutlineColor(sf::Color::Blue);
                } else {
                    _isQuantitySelected = false;
                    _quantityBox.setOutlineColor(sf::Color::Black);
                }
                if (_submitButton.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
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
        _win.draw(_pizzaSlider);
        _win.draw(_pizzaText);
        _win.draw(_sizeSlider);
        _win.draw(_sizeText);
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
        if (_logLines.size() > 10)
            _logLines.erase(_logLines.begin());
        std::string consoleText;
        for (const auto& logLine : _logLines) {
            consoleText += logLine + "\n";
        }
        _consoleText.setString(consoleText);
    }
}
