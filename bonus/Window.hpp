#ifndef WINDOW_HPP
#define WINDOW_HPP
#ifdef __APPLE__
#include "SfmlFix.hpp"
#endif
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include "../src/Reception/AReception.hpp"
#include "../src/common/Pizza.hpp"
#include <map>
#include <sstream>

namespace gui {
    class Window : public Reception::AReception {
    public:
        Window(int m, int n, int t);
        ~Window() override;
        void run();

    private:
        void initGUI();
        void updateSliderText();
        void handleEvents();
        void handleSubmitButton();
        void draw();
        void addLogLine(const std::string& line);

        sf::RenderWindow                    _win;
        sf::Font                            _font;
        // *********** GUI elements ***************
        sf::RectangleShape                  _pizzaSlider;
        sf::Text                            _pizzaText;
        PizzaType                           _currentPizza;
        std::map<PizzaType, std::string>    _pizzaTypes;
        sf::RectangleShape                  _sizeSlider;
        sf::Text                            _sizeText;
        PizzaSize                           _currentSize;
        std::map<PizzaSize, std::string>    _pizzaSizes;
        sf::RectangleShape                  _quantityBox;
        sf::Text                            _quantityText;
        std::string                         _quantityStr;
        bool                                _isQuantitySelected;
        sf::RectangleShape                  _submitButton;
        sf::Text                            _submitText;
        sf::RectangleShape                  _console;
        sf::Text                            _consoleText;
        std::vector<std::string>            _logLines;
    };
}
#endif
