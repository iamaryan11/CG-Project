#include <iostream>
#include <vector>
#include <cmath>
#include <GLUT/glut.h> // Use <GLUT/glut.h> or <GL/glut.h> on macOS

using namespace std;

// --- Global Variables ---
int edges;
vector<int> pntX; // Original X coordinates
vector<int> pntY; // Original Y coordinates

// Transformation Factors
int transX, transY;     // Translation factors
double scaleX, scaleY;  // Scaling factors
double shearX, shearY;  // Shearing factors

// --- Drawing Functions ---

// Function to draw the original polygon (Red)
void drawPolygon()
{
    glBegin(GL_POLYGON);
    glColor3f(1.0, 0.0, 0.0); // Red
    for (int i = 0; i < edges; i++)
    {
        glVertex2i(pntX[i], pntY[i]);
    }
    glEnd();
}

// Function to draw the Translated polygon (Green)
void drawPolygonTrans()
{
    glBegin(GL_POLYGON);
    glColor3f(0.0, 1.0, 0.0); // Green
    for (int i = 0; i < edges; i++)
    {
        // Translation: x' = x + Tx, y' = y + Ty
        glVertex2i(pntX[i] + transX, pntY[i] + transY);
    }
    glEnd();
}

// Function to draw the Scaled polygon (Blue)
void drawPolygonScale()
{
    glBegin(GL_POLYGON);
    glColor3f(0.0, 0.0, 1.0); // Blue
    for (int i = 0; i < edges; i++)
    {
        // Scaling: x' = x * Sx, y' = y * Sy (assuming scaling about the origin (0,0))
        // We use round() to convert double results back to int coordinates for glVertex2i
        int newX = static_cast<int>(round(pntX[i] * scaleX));
        int newY = static_cast<int>(round(pntY[i] * scaleY));
        glVertex2i(newX, newY);
    }
    glEnd();
}

// Function to draw the Sheared polygon (Yellow)
void drawPolygonShear()
{
    glBegin(GL_POLYGON);
    glColor3f(1.0, 1.0, 0.0); // Yellow
    for (int i = 0; i < edges; i++)
    {
        // Shearing:
        // X-Shear: x' = x + Shx * y, y' = y
        // Y-Shear: x' = x, y' = y + Shy * x
        
        // This example demonstrates X-Shearing:
        int newX = static_cast<int>(round(pntX[i] + shearX * pntY[i]));
        int newY = pntY[i]; // Y-coordinate remains unchanged for X-Shear
        
        // If you wanted Y-Shearing:
        // int newX = pntX[i];
        // int newY = static_cast<int>(round(pntY[i] + shearY * pntX[i]));

        glVertex2i(newX, newY);
    }
    glEnd();
}

// --- OpenGL Initialization and Display ---

void myInit(void)
{
    glClearColor(1.0, 1.0, 1.0, 0.0); // White background
    glColor3f(0.0f, 0.0f, 0.0f);
    glPointSize(4.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Set up a large 2D coordinate system to accommodate transformations
    gluOrtho2D(-640.0, 640.0, -480.0, 480.0); 
}

void myDisplay(void)
{
    glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer
    
    // Draw all transformation results
    drawPolygon();        // Red (Original)
    drawPolygonTrans();   // Green (Translated)
    drawPolygonScale();   // Blue (Scaled)
    drawPolygonShear();   // Yellow (Sheared)
    

    glFlush(); // Force execution of OpenGL commands
}

// --- Main Program ---
int main(int argc, char** argv)
{
    cout << "\n\n--- 2D Transformations ---\n" << endl;
    
    // 1. Get Polygon Data
    cout << "Enter no of edges: ";
    if (!(cin >> edges) || edges < 3) {
        cerr << "Error: Number of edges must be a number >= 3." << endl;
        return 1;
    }
    
    int pntX_in, pntY_in;
    for (int i = 0; i < edges; i++)
    {
        cout << "Enter co-ordinates for vertex " << i + 1 << " (x y): ";
        cin >> pntX_in >> pntY_in;
        pntX.push_back(pntX_in);
        pntY.push_back(pntY_in);
    }
    
    // 2. Get Transformation Factors
    cout << "\n--- Transformation Factors ---\n";
    
    cout << "Enter the translation factors (Tx Ty): ";
    cin >> transX >> transY;
    
    cout << "Enter the scaling factors (Sx Sy): ";
    cin >> scaleX >> scaleY;
    
    cout << "Enter the X-shearing factor (Shx): ";
    cin >> shearX;
    
    // Initialize GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(640, 480);
    glutInitWindowPosition(100, 150);
    glutCreateWindow("2D Transformations: Translation, Scaling, Shearing");
    
    // Register callbacks
    glutDisplayFunc(myDisplay);
    myInit();
    
    // Start event loop
    glutMainLoop();
    
    return 0;
}