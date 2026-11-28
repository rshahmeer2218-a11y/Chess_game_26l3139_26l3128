
#include <iostream>
#include <SFML/Graphics.hpp>
using namespace std;
using namespace sf;
int main()
{
    // Create game window
    RenderWindow window(VideoMode({ 800, 800 }), "Chess Game");
    // Set frame rate
    window.setFramerateLimit(60);

    // Game loop
    while (window.isOpen())
    {
        // Handle window events
        while (const optional<Event> event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
           window.close();
        }
        // Drawing
        window.clear(Color(40, 40, 40));
        window.display();
    }
    return 0;
}
