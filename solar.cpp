#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <cmath>
#include <iostream>

#define GL_SILENCE_DEPRECATION
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// --- Global Variables ---
// Orbital and axial rotation angles
float orbit_angle_mercury = 0.0f;
float orbit_angle_earth = 0.0f;
float orbit_angle_mars = 0.0f;
float orbit_angle_jupiter = 0.0f;
float orbit_angle_saturn = 0.0f;
float orbit_angle_uranus = 0.0f;
float orbit_angle_neptune = 0.0f;
float axial_spin_angle = 0.0f;
float moon_orbit_angle = 0.0f; // New angle for the Moon

// Camera control variables (using existing mouse/keyboard setup)
float camera_distance = 35.0f; // Increased initial distance for wider view
float camera_angle_y = 0.0f;   
float camera_angle_x = 20.0f;  
float camera_pos[3] = {0.0f, 0.0f, 0.0f}; 

// Constants for modeling
const float SUN_RADIUS = 1.0f;
const float AXIAL_SPIN_SPEED = 50.0f; 

// Planet data structure
struct Planet {
    float orbit_radius;
    float planet_radius;
    float orbit_speed;
    float r, g, b;
    float* orbit_angle_ptr; 
    bool has_moon;
};

// --- Updated and Added Planets ---
// Changed colors for better distinction and realism
Planet mercury = {2.0f, 0.15f, 40.0f, 0.55f, 0.55f, 0.55f, &orbit_angle_mercury, false}; // Darker Gray
Planet earth = {3.5f, 0.3f, 10.0f, 0.1f, 0.6f, 0.3f, &orbit_angle_earth, true};       // Green/Blue for life
Planet mars = {5.0f, 0.25f, 8.0f, 0.9f, 0.4f, 0.1f, &orbit_angle_mars, false};        // Burnt Orange
Planet jupiter = {8.0f, 0.8f, 3.0f, 0.9f, 0.7f, 0.5f, &orbit_angle_jupiter, false};   // Light Orange/Brown
Planet saturn = {11.0f, 0.6f, 2.0f, 0.9f, 0.8f, 0.6f, &orbit_angle_saturn, false};   // Pale Yellow/Brown
Planet uranus = {14.0f, 0.5f, 1.5f, 0.5f, 0.8f, 0.9f, &orbit_angle_uranus, false};    // Cyan/Light Blue
Planet neptune = {17.0f, 0.5f, 1.0f, 0.3f, 0.5f, 0.9f, &orbit_angle_neptune, false};  // Deep Blue

// --- Helper Functions ---

// New: Draw Saturn's Rings
void drawSaturnRings() {
    glDisable(GL_LIGHTING); // Rings are thin, easier to draw without complex lighting
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // Standard alpha blending
    
    // Tilt the rings 20 degrees for visual effect
    glRotatef(20.0f, 1.0f, 0.0f, 0.0f); 

    // Draw multiple rings (a disc) using quads
    int num_segments = 60;
    float inner_radius = saturn.planet_radius * 1.2f;
    float outer_radius = saturn.planet_radius * 2.5f;

    // Outer Ring (brighter)
    glColor4f(0.8f, 0.7f, 0.6f, 0.7f); // Light brown, semi-transparent
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= num_segments; i++) {
        float angle = i * 2.0f * M_PI / num_segments;
        float x = cos(angle);
        float z = sin(angle);
        glVertex3f(x * inner_radius, 0.0f, z * inner_radius);
        glVertex3f(x * outer_radius, 0.0f, z * outer_radius);
    }
    glEnd();
    
    // Draw the gap (inner ring) to simulate ring divisions
    float gap_inner = saturn.planet_radius * 1.4f;
    float gap_outer = saturn.planet_radius * 2.3f;
    glColor4f(0.4f, 0.3f, 0.2f, 0.5f); // Darker color for inner ring
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= num_segments; i++) {
        float angle = i * 2.0f * M_PI / num_segments;
        float x = cos(angle);
        float z = sin(angle);
        glVertex3f(x * gap_inner, 0.0f, z * gap_inner);
        glVertex3f(x * gap_outer, 0.0f, z * gap_outer);
    }
    glEnd();

    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

// New: Draw Earth's Moon
void drawMoon() {
    // Constants for the Moon
    const float MOON_ORBIT_RADIUS = 0.5f;
    const float MOON_RADIUS = 0.1f;
    const float MOON_ORBIT_SPEED = 150.0f; // Fast orbit for visual interest

    glPushMatrix();
        // 1. Orbit around the Earth
        moon_orbit_angle = fmod(glutGet(GLUT_ELAPSED_TIME) / 1000.0f * MOON_ORBIT_SPEED, 360.0f);
        glRotatef(moon_orbit_angle, 0.0f, 1.0f, 0.0f); 
        
        // 2. Position the Moon away from Earth
        glTranslatef(MOON_ORBIT_RADIUS, 0.0f, 0.0f);
        
        // 3. Draw the Moon
        GLfloat moon_color[] = {0.8f, 0.8f, 0.8f, 1.0f}; // Light gray
        glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, moon_color);
        glutSolidSphere(MOON_RADIUS, 15, 15);
        
    glPopMatrix();
}

void drawPlanet(const Planet& p) {
    glPushMatrix();
        // A. Orbital Rotation around the Sun
        glRotatef(*p.orbit_angle_ptr, 0.0f, 1.0f, 0.0f); 
        
        // B. Position the Planet at its orbit radius
        glTranslatef(p.orbit_radius, 0.0f, 0.0f); 

        // C. Axial Rotation (Spin on its own axis)
        glRotatef(axial_spin_angle, 0.0f, 1.0f, 0.0f); 
        
        // D. Draw the Planet Sphere
        GLfloat planet_color[] = {p.r, p.g, p.b, 1.0f};
        glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, planet_color);
        
        glutSolidSphere(p.planet_radius, 30, 30);
        
        // E. Add special features
        if (p.orbit_radius == saturn.orbit_radius) {
            drawSaturnRings();
        }
        if (p.has_moon) {
            drawMoon();
        }
        
    glPopMatrix();
}

// Draw Orbits and Stars (unchanged from advanced version)
void drawOrbit(float radius) {
    glDisable(GL_LIGHTING);
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++) {
        float angle = i * M_PI / 180.0f;
        glVertex3f(radius * cos(angle), 0.0f, radius * sin(angle));
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

void drawStars() {
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(1.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < 5000; ++i) {
        float x = (float)(rand() % 200 - 100);
        float y = (float)(rand() % 200 - 100);
        float z = (float)(rand() % 200 - 100);
        glVertex3f(x, y, z);
    }
    glEnd();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

// --- Animation/Idle Callback ---
void animate() {
    float time_s = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    
    // Update all planet orbital angles
    *mercury.orbit_angle_ptr = fmod(time_s * mercury.orbit_speed, 360.0f);
    *earth.orbit_angle_ptr = fmod(time_s * earth.orbit_speed, 360.0f);
    *mars.orbit_angle_ptr = fmod(time_s * mars.orbit_speed, 360.0f);
    *jupiter.orbit_angle_ptr = fmod(time_s * jupiter.orbit_speed, 360.0f);
    *saturn.orbit_angle_ptr = fmod(time_s * saturn.orbit_speed, 360.0f);
    *uranus.orbit_angle_ptr = fmod(time_s * uranus.orbit_speed, 360.0f);
    *neptune.orbit_angle_ptr = fmod(time_s * neptune.orbit_speed, 360.0f);

    axial_spin_angle = fmod(time_s * AXIAL_SPIN_SPEED, 360.0f);

    glutPostRedisplay();
}

// --- Main Drawing Function ---
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Camera Setup (uses global camera_distance, camera_angle_x/y)
    float camX = camera_distance * sin(camera_angle_y * M_PI / 180.0f) * cos(camera_angle_x * M_PI / 180.0f);
    float camY = camera_distance * sin(camera_angle_x * M_PI / 180.0f);
    float camZ = camera_distance * cos(camera_angle_y * M_PI / 180.0f) * cos(camera_angle_x * M_PI / 180.0f);

    gluLookAt(camX + camera_pos[0], camY + camera_pos[1], camZ + camera_pos[2], 
              camera_pos[0], camera_pos[1], camera_pos[2],
              0.0f, 1.0f, 0.0f);
              
    drawStars();

    // --- Draw the Sun (Center) ---
    glPushMatrix();
        // Sun Color and Glow: Made the Sun Brighter (1.0, 0.8, 0.0)
        GLfloat sun_color[] = {1.0f, 0.8f, 0.0f, 1.0f}; 
        glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, sun_color);
        glMaterialfv(GL_FRONT, GL_EMISSION, sun_color);
        
        glRotatef(axial_spin_angle / 5.0f, 0.0f, 1.0f, 0.0f); 
        glutSolidSphere(SUN_RADIUS, 50, 50);

        // Sun "flare" or glow effect (Blending)
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE); 
        
        glColor4f(1.0f, 0.7f, 0.1f, 0.6f); 
        glutSolidSphere(SUN_RADIUS * 1.2f, 50, 50);
        
        glDisable(GL_BLEND);
        glEnable(GL_LIGHTING);
    glPopMatrix();
    
    // Reset emission after drawing the sun
    GLfloat no_emission[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT, GL_EMISSION, no_emission);

    // --- Draw All Planets and Orbits ---
    // Inner Planets
    drawOrbit(mercury.orbit_radius); drawPlanet(mercury);
    drawOrbit(earth.orbit_radius); drawPlanet(earth);
    drawOrbit(mars.orbit_radius); drawPlanet(mars);
    
    // Outer Planets
    drawOrbit(jupiter.orbit_radius); drawPlanet(jupiter);
    drawOrbit(saturn.orbit_radius); drawPlanet(saturn);
    drawOrbit(uranus.orbit_radius); drawPlanet(uranus);
    drawOrbit(neptune.orbit_radius); drawPlanet(neptune);
    
    glutSwapBuffers();
}

// --- Keyboard, Mouse, and Setup Functions (Unchanged) ---
void keyboard(unsigned char key, int x, int y) {
    float move_speed = 0.5f;
    switch (key) {
        case '+': case '=':
            camera_distance -= 1.0f;
            if (camera_distance < 2.0f) camera_distance = 2.0f;
            break;
        case '-': case '_':
            camera_distance += 1.0f;
            if (camera_distance > 50.0f) camera_distance = 50.0f;
            break;
        case 'w': // Move camera target forward
            camera_pos[0] += sin(camera_angle_y * M_PI / 180.0f) * cos(camera_angle_x * M_PI / 180.0f) * move_speed;
            camera_pos[1] += sin(camera_angle_x * M_PI / 180.0f) * move_speed;
            camera_pos[2] += cos(camera_angle_y * M_PI / 180.0f) * cos(camera_angle_x * M_PI / 180.0f) * move_speed;
            break;
        case 's': // Move camera target backward
            camera_pos[0] -= sin(camera_angle_y * M_PI / 180.0f) * cos(camera_angle_x * M_PI / 180.0f) * move_speed;
            camera_pos[1] -= sin(camera_angle_x * M_PI / 180.0f) * move_speed;
            camera_pos[2] -= cos(camera_angle_y * M_PI / 180.0f) * cos(camera_angle_x * M_PI / 180.0f) * move_speed;
            break;
        case 'a': // Pan left
            camera_pos[0] -= cos(camera_angle_y * M_PI / 180.0f) * move_speed;
            camera_pos[2] += sin(camera_angle_y * M_PI / 180.0f) * move_speed;
            break;
        case 'd': // Pan right
            camera_pos[0] += cos(camera_angle_y * M_PI / 180.0f) * move_speed;
            camera_pos[2] -= sin(camera_angle_y * M_PI / 180.0f) * move_speed;
            break;
        case 'q': // Pan up
            camera_pos[1] += move_speed;
            break;
        case 'e': // Pan down
            camera_pos[1] -= move_speed;
            break;
        case 'r': // Reset camera
            camera_distance = 25.0f;
            camera_angle_y = 0.0f; camera_angle_x = 20.0f;
            camera_pos[0] = 0.0f; camera_pos[1] = 0.0f; camera_pos[2] = 0.0f;
            break;
        case 27: exit(0); break;
    }
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y);
void motion(int x, int y);

void init() {
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); 

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL); 
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    GLfloat light_position[] = {0.0f, 0.0f, 0.0f, 1.0f};
    GLfloat light_ambient[] = {0.05f, 0.05f, 0.05f, 1.0f}; 
    GLfloat light_diffuse[] = {1.0f, 1.0f, 1.0f, 1.0f};   
    GLfloat light_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};  

    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular); 
    
    glEnable(GL_POINT_SMOOTH);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
}

void reshape(int width, int height) {
    if (height == 0) height = 1;
    float aspect = (float)width / (float)height;

    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, aspect, 0.1f, 1000.0f);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    // Boilerplate setup...
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1200, 800); 
    glutCreateWindow("Full 3D Solar System Viewer");
    
    init();
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(animate);
    glutKeyboardFunc(keyboard);
    // You'll need to define mouse and motion functions in your local code if they are separate
    
    std::cout << "--- Full Solar System Controls ---\n";
    std::cout << "Mouse Left Click & Drag: Rotate Camera\n";
    std::cout << "Mouse Scroll Wheel / +/-: Zoom In/Out\n";
    std::cout << "W/A/S/D/Q/E: Pan Camera Target\n";
    std::cout << "R: Reset Camera Position\n";
    
    glutMainLoop();
    
    return 0;
}