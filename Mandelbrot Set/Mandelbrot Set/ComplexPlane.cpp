#include "Complexplane.h"
#include <thread>
#include <vector>
ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
{


	m_pixel_size = Vector2u(pixelWidth, pixelHeight);
	m_aspectRatio = (float)pixelWidth / (float)pixelHeight;
	m_plane_center = Vector2f(0.0f, 0.0f);
	m_plane_size = Vector2f(BASE_WIDTH, BASE_HEIGHT* m_aspectRatio);
	
	m_zoomCount = 0;
	m_state = State::CALCULATING;
	m_vArray.setPrimitiveType(Points);
	m_vArray.resize(m_pixel_size.x * m_pixel_size.y);
}
void ComplexPlane::draw(RenderTarget& target, RenderStates states) const
{
	target.draw(m_vArray, states);
}

void ComplexPlane::calculateRows(int startRow, int endRow)
{
    for (int i = startRow; i < endRow; i++)
    {
        for (unsigned int j = 0; j < m_pixel_size.x; j++)
        {
            int index = j + i * m_pixel_size.x;

            m_vArray[index].position =
                Vector2f((float)j, (float)i);

            Vector2f coord =
                mapPixelToCoords(Vector2i(j, i));

            size_t count =
                countIterations(coord);

            Uint8 r, g, b;

            iterationsToRGB(count, r, g, b);

            m_vArray[index].color =
                Color(r, g, b);
        }
    }
}
void ComplexPlane::updateRender()
{
    if (m_state == PlaneState::CALCULATING)
    {
        unsigned int numThreads =
            std::thread::hardware_concurrency();

        if (numThreads == 0)
            numThreads = 4;

        std::vector<std::thread> workers;

        int rowsPerThread =
            m_pixel_size.y / numThreads;

        for (unsigned int t = 0;
             t < numThreads;
             t++)
        {
            int startRow =
                t * rowsPerThread;

            int endRow =
                (t == numThreads - 1)
                ? m_pixel_size.y
                : startRow + rowsPerThread;

            workers.push_back(
                std::thread(
                    &ComplexPlane::calculateRows,
                    this,
                    startRow,
                    endRow));
        }

        for (auto& th : workers)
        {
            th.join();
        }

        m_state = PlaneState::DISPLAYING;
    }
}
void ComplexPlane::zoomIn()
{
	m_zoomCount++;
	m_plane_size = Vector2f(BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount), BASE_HEIGHT * pow(BASE_ZOOM, m_zoomCount) * m_aspectRatio);
	m_state = State::CALCULATING; {}
}
void ComplexPlane::zoomOut() {
	m_zoomCount--;
	m_plane_size = Vector2f(BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount), BASE_HEIGHT * pow(BASE_ZOOM, m_zoomCount) * m_aspectRatio);
	m_state = State::CALCULATING;
}
void ComplexPlane::setCenter(Vector2i mousePixel)
{				
	Vector2f coord = mapPixelToCoords(mousePixel);

	m_plane_center = coord;

	m_state = State::CALCULATING;
}
void ComplexPlane::setMouseLocation(Vector2i mousePixel)
{
	m_mouseLocation = mapPixelToCoords(mousePixel);

}
void ComplexPlane::loadText(Text& text)
{ 
	stringstream ss;
	ss<<"Mandelbrot Set";
	
	// Display center coordinates
	ss << "Center: (" << m_plane_center.x << ","
		<< m_plane_center.y << ")" << endl;

	// Display cursor coordinates
	ss << "Cursor: (" << m_mouseLocation.x << ","
		<< m_mouseLocation.y << ")" << endl;

	// Display zoom instructions
	ss << "Left-click to Zoom in" << endl;
	ss << "Right-click to Zoom out" << endl;

	// Set SFML text
	text.setString(ss.str());
}

size_t ComplexPlane::countIterations(Vector2f coord) {
	// Initialize z to 0
	Vector2f z(0.0f, 0.0f);
	size_t count = 0;
	int MAX_ITERATIONS = 64;
	// Iterate until the magnitude of z exceeds 2 or the maximum number of iterations is reached
	while (count < MAX_ITERATIONS && (z.x * z.x + z.y * z.y) <= 4.0f) {
		// Calculate the next value of z using the Mandelbrot formula: z = z^2 + c
		float xTemp = z.x * z.x - z.y * z.y + coord.x;
		z.y = 2.0f * z.x * z.y + coord.y;
		z.x = xTemp;
		count++;
	}
	return count;
}
void ComplexPlane::iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b) {
	if (count == MAX_ITER) {
		r = g = b = 0; // Black for points inside the Mandelbrot set
	}
	else {
		// Map the iteration count to a color gradient
		float t = static_cast<float>(count) / MAX_ITER;
		r = static_cast<Uint8>(9 * (1 - t) * t * t * t * 255);
		g = static_cast<Uint8>(15 * (1 - t) * (1 - t) * t * t * 255);
		b = static_cast<Uint8>(8.5 * (1 - t) * (1 - t) * (1 - t) * t * 255);
	}
}

Vector2f ComplexPlane::mapPixelToCoords(Vector2i mousePixel)
{
	float x = m_plane_center.x + (mousePixel.x - m_pixel_size.x / 2.0f) * (m_plane_size.x / m_pixel_size.x);
	float y = m_plane_center.y + (mousePixel.y - m_pixel_size.y / 2.0f) * (m_plane_size.y / m_pixel_size.y);
	return Vector2f(x, y);
}
