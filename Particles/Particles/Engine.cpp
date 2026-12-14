#include "Engine.h"



Engine::Engine()
{
    m_Window.create(VideoMode::getDesktopMode(), "Particle Engine");
}

void Engine::run()
{
    Clock clock;
   
    cout << "Starting Particle unit tests..." << endl;
    Particle p(m_Window, 4, { (int)m_Window.getSize().x / 2, (int)m_Window.getSize().y / 2 });
    p.unitTests();
    cout << "Unit tests complete.  Starting engine..." << endl;

    while (m_Window.isOpen())
    {
        // Restart clock
        Time dt = clock.restart();

        // Convert time to seconds
        float dtAsSeconds = dt.asSeconds();

        // Handle user input
        input();

        // Update particle positions and movement
        update(dtAsSeconds);

        // Draw everything
        draw();
    }
}

void Engine::input()
{
    Event event;

    while (m_Window.pollEvent(event))
    {
        // Handle window close button
        if (event.type == Event::Closed)
        {
            m_Window.close();
        }

        // Handle Escape key
        if (event.type == Event::KeyPressed)
        {
            if (event.key.code == Keyboard::Escape)
            {
                m_Window.close();
            }
        }

        // Handle left mouse button
        if (event.type == Event::MouseButtonPressed)
        {
            if (event.mouseButton.button == Mouse::Left)
            {
                // Get mouse click position
                Vector2i mousePosition = Mouse::getPosition(m_Window);

                // Create 5 particles
                for (int i = 0; i < 5; i++)
                {
                    int numPoints = 25 + rand() % 26;

                    m_particles.push_back(Particle(m_Window, numPoints, mousePosition));
                }
            }
        }
    }
}
    void Engine::update(float dtAsSeconds)
    {
        for (auto particle = m_particles.begin(); particle != m_particles.end(); )
        {
            if (particle->getTTL() > 0.0f)
            {
                particle->update(dtAsSeconds);
                particle++;
            }
            else
            {
               particle = m_particles.erase(particle);
            }
        }

    }
    void Engine::draw()
    {
        m_Window.clear();

        for (auto& particle : m_particles)
        {
            m_Window.draw(particle);
        }

        m_Window.display();
    }