#pragma once

#include <SFML/Graphics.hpp>
#include <complex>
#include <sstream>
#include <cmath>

using namespace sf;
using namespace std;

const unsigned int MAX_ITER = 64;
const float BASE_WIDTH = 4.0f;
const float BASE_HEIGHT = 4.0f;
const float BASE_ZOOM = 0.5f;

enum class State
{
    CALCULATING,
    DISPLAYING
};

class ComplexPlane : public Drawable
{
private:

    Vector2u m_pixel_size;

    Vector2f m_plane_center;
    Vector2f m_plane_size;

    Vector2f m_mouseLocation;

    float m_aspectRatio;

    int m_zoomCount;

    State m_state;

    VertexArray m_vArray;
    void calculateRows(int startRow, int endRow);

public:

    ComplexPlane(int pixelWidth, int pixelHeight);

    void updateRender();

    void zoomIn();
    void zoomOut();

    void setCenter(Vector2i mousePixel);
    void setMouseLocation(Vector2i mousePixel);

    void loadText(Text& text);

    size_t countIterations(Vector2f coord);

    void iterationsToRGB(size_t count,
        Uint8& r,
        Uint8& g,
        Uint8& b);

    Vector2f mapPixelToCoords(Vector2i mousePixel);

protected:

    virtual void draw(RenderTarget& target,
        RenderStates states) const;
};


