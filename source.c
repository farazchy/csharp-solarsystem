// A M Azizul Hassan Chy 2022521460108
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define M_PI if not already defined
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Define GL_MULTISAMPLE if not already defined
#ifndef GL_MULTISAMPLE
#define GL_MULTISAMPLE 0x809D
#endif

// Define SOLAR_YEAR
#define SOLAR_YEAR 360.0f

// Constants for the Solar System
#define MERCURY_YEAR 88
#define VENUS_YEAR 225
#define EARTH_YEAR 365
#define MARS_YEAR 687
#define JUPITER_YEAR 4333
#define SATURN_YEAR 10759
#define URANUS_YEAR 30687
#define NEPTUNE_YEAR 60190
#define MOON_ORBIT 1.0f // Increased Moon orbit

#define SUN_RADIUS 2.0f            // Increased Sun radius
#define MERCURY_RADIUS 0.2f
#define VENUS_RADIUS 0.3f
#define EARTH_RADIUS 0.35f
#define MARS_RADIUS 0.25f
#define JUPITER_RADIUS 0.8f
#define SATURN_RADIUS 0.7f
#define URANUS_RADIUS 0.6f
#define NEPTUNE_RADIUS 0.6f
#define MOON_RADIUS 0.1f

#define MERCURY_ORBIT 5.0f
#define VENUS_ORBIT 7.0f
#define EARTH_ORBIT 9.0f
#define MARS_ORBIT 11.0f
#define JUPITER_ORBIT 15.0f
#define SATURN_ORBIT 19.0f
#define URANUS_ORBIT 23.0f
#define NEPTUNE_ORBIT 27.0f

#define ASTEROID_COUNT 200
#define STAR_COUNT 500              // Increased star count for denser starfield

// Texture IDs
static GLuint textures[11]; // 0-7 planets, 8 sun, 9 moon, 10 background

// Rotation and orbit angles
static float orbits[] = { MERCURY_ORBIT, VENUS_ORBIT, EARTH_ORBIT, MARS_ORBIT, JUPITER_ORBIT, SATURN_ORBIT, URANUS_ORBIT, NEPTUNE_ORBIT };
static float radii[] = { MERCURY_RADIUS, VENUS_RADIUS, EARTH_RADIUS, MARS_RADIUS, JUPITER_RADIUS, SATURN_RADIUS, URANUS_RADIUS, NEPTUNE_RADIUS };
static float rotationsOrbit[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
static float rotationsAxis[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

static float moonOrbitAngle = 0.0f;

// Sun rotation
static float sunRotation = 0.0f;

// Global rotation of solar system
static float globalRotation = 0.0f;

// Orbit speed control
static float orbitSpeed = 1.0f; // Increased speed multiplier
static int speedStep = 0;        // Keeps track of speed changes (0 to 4)

// Asteroid positions and sizes
static float asteroidPositions[ASTEROID_COUNT][3];
static float asteroidSizes[ASTEROID_COUNT];

// Star positions and brightness
static float stars[STAR_COUNT][3];
static float starBrightness[STAR_COUNT];

// Planet Names and Descriptions
static const char* planetNames[] = { "Mercury", "Venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune" };
static const char* planetDescriptions[] = {
    "Mercury: The smallest planet, closest to the Sun.",
    "Venus: The hottest planet with a thick, toxic atmosphere.",
    "Earth: Our home planet, the only one known to support life.",
    "Mars: The Red Planet, known for its iron oxide surface.",
    "Jupiter: The largest planet with a Great Red Spot.",
    "Saturn: Known for its prominent ring system.",
    "Uranus: An ice giant with a unique sideways rotation.",
    "Neptune: The farthest planet, known for its strong winds."
};

// Display Lists
static GLuint displayListOrbits = 0;

// Simulation control flags
static int showAsteroidBelt = 1;
static int showLighting = 1;
static int showBackground = 1;

// Description display flag
static int showDescriptions = 0;

// Orbits display flag
static int showOrbits = 1;

// Rotation flags
static int showGlobalRotation = 0;   // Initially no global rotation
static int showPlanetRotation = 0;   // Initially no planet rotation

// Time variable for star twinkling
static float timeValue = 0.0f;

// Emissive properties for planets and sun
static GLfloat planetEmissive[4] = { 0.1f, 0.1f, 0.1f, 1.0f };
static GLfloat sunEmissive[4] = { 0.7f, 0.7f, 0.2f, 1.0f };   // Slightly increased emissive
static GLfloat moonEmissive[4] = { 0.05f, 0.05f, 0.05f, 1.0f };

// Currently focused planet (-1 means no focus)
static int focusedPlanet = -1;

// Pause flag
static int isPaused = 0;

// Camera control
static float cameraZoom = -50.0f;
static float cameraAngleX = 0.0f, cameraAngleY = 0.0f;
static int lastMouseX = 0, lastMouseY = 0;
static int isDragging = 0;

// Function prototypes
static GLuint loadTexture(const char* filename);
static void drawTexturedSphere(GLuint texture, float radius, GLfloat emissiveColor[4]);
static void drawStars(void);
static void drawAsteroidBelt(void);
static void drawRings(float innerRadius, float outerRadius);
static void render2DText(const char* text, float x, float y, void* font);
static void renderDescriptionBox(const char* text);
static void displayPlanetDescriptions(void);
static void displayScene(void);
static void toggleLightingFunc(int enable);
static void handleKeyboard(unsigned char key, int x, int y);
static void handleMouse(int button, int state, int x, int y);
static void handleMotion(int x, int y);
static void idleFunc(void);
static void reshapeFunc(int w, int h);
static void initializeSystem(void);
static void setCameraFocus(int planetIndex);

// Function implementations

// Function to load BMP textures supporting 24-bit and 32-bit bit depths
static GLuint loadTexture(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return 0;
    }

    unsigned char header[54];
    if (fread(header, sizeof(unsigned char), 54, file) != 54) {
        printf("Error: Not a correct BMP file (header size) - %s\n", filename);
        fclose(file);
        return 0;
    }

    // Check the BMP signature
    if (header[0] != 'B' || header[1] != 'M') {
        printf("Error: Not a correct BMP file (signature) - %s\n", filename);
        fclose(file);
        return 0;
    }

    // Read image dimensions and bit depth
    int width = *(int*)&header[18];
    int height = *(int*)&header[22];
    short bitsPerPixel = *(short*)&header[28];
    int compression = *(int*)&header[30];

    if (compression != 0) {
        printf("Error: Compressed BMP files are not supported - %s\n", filename);
        fclose(file);
        return 0;
    }

    // Only support 24-bit and 32-bit BMPs
    if (bitsPerPixel != 24 && bitsPerPixel != 32) {
        printf("Error: Unsupported BMP bit depth (%d) in %s\n", bitsPerPixel, filename);
        fclose(file);
        return 0;
    }

    // Calculate the size of the image data
    int bytesPerPixel = bitsPerPixel / 8;
    int row_padded = (width * bytesPerPixel + 3) & (~3);
    unsigned char* data = (unsigned char*)malloc(row_padded * height);
    if (!data) {
        printf("Error: Unable to allocate memory for texture %s\n", filename);
        fclose(file);
        return 0;
    }

    // Read the image data
    if (fread(data, sizeof(unsigned char), row_padded * height, file) != (size_t)(row_padded * height)) {
        printf("Error: Failed to read BMP data from %s\n", filename);
        free(data);
        fclose(file);
        return 0;
    }
    fclose(file);

    // Determine the format
    GLenum format = (bitsPerPixel == 32) ? GL_RGBA : GL_RGB;

    // Convert BGR to RGB and flip vertically
    unsigned char* rgbData = (unsigned char*)malloc(width * height * bytesPerPixel);
    if (!rgbData) {
        printf("Error: Unable to allocate memory for RGB data of texture %s\n", filename);
        free(data);
        return 0;
    }

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int bmpIndex = (i * row_padded) + (j * bytesPerPixel);
            int rgbIndex = ((height - i - 1) * width + j) * bytesPerPixel;
            for (int k = 0; k < bytesPerPixel; k++) {
                // Swap BGR to RGB
                if (bitsPerPixel == 32) {
                    if (k < 3) {
                        rgbData[rgbIndex + k] = data[bmpIndex + (2 - k)];
                    }
                    else { // Alpha channel
                        rgbData[rgbIndex + k] = data[bmpIndex + k];
                    }
                }
                else { // 24-bit
                    rgbData[rgbIndex + k] = data[bmpIndex + (2 - k)];
                }
            }
        }
    }

    free(data);

    // Generate and bind the texture
    GLuint texture;
    glGenTextures(1, &texture);
    if (texture == 0) {
        printf("Error: Could not generate texture ID for %s\n", filename);
        free(rgbData);
        return 0;
    }
    glBindTexture(GL_TEXTURE_2D, texture);

    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); // Use mipmaps
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // Generate mipmaps using gluBuild2DMipmaps
    gluBuild2DMipmaps(GL_TEXTURE_2D, format, width, height, format, GL_UNSIGNED_BYTE, rgbData);

    free(rgbData);
    printf("Loaded texture: %s (Width: %d, Height: %d, Bits: %d)\n", filename, width, height, bitsPerPixel);
    return texture;
}

// Function to draw a textured sphere with emissive properties
static void drawTexturedSphere(GLuint texture, float radius, GLfloat emissiveColor[4]) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);

    // Set material emissive property
    glMaterialfv(GL_FRONT, GL_EMISSION, emissiveColor);

    GLUquadric* quad = gluNewQuadric();
    gluQuadricTexture(quad, GL_TRUE);
    gluQuadricNormals(quad, GLU_SMOOTH);
    gluSphere(quad, radius, 50, 50);
    gluDeleteQuadric(quad);

    // Reset emissive property to black
    GLfloat black[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, black);

    glDisable(GL_TEXTURE_2D);
}

// Function to draw stars with varying brightness (twinkling effect)
static void drawStars(void) {
    glDisable(GL_LIGHTING);
    glPointSize(2.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < STAR_COUNT; i++) {
        float brightness = starBrightness[i] * (0.75f + 0.25f * sinf(timeValue + (float)i));
        glColor3f(brightness, brightness, brightness);
        glVertex3f(stars[i][0], stars[i][1], stars[i][2]);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

// Function to draw the asteroid belt
static void drawAsteroidBelt(void) {
    if (!showAsteroidBelt) return; // Toggle asteroid belt display

    glDisable(GL_LIGHTING);
    glColor3f(0.7f, 0.7f, 0.7f);
    for (int i = 0; i < ASTEROID_COUNT; i++) {
        glPushMatrix();
        glTranslatef(asteroidPositions[i][0], asteroidPositions[i][1], asteroidPositions[i][2]);
        float size = asteroidSizes[i];
        glutSolidSphere(size, 10, 10);
        glPopMatrix();
    }
    glEnable(GL_LIGHTING);
}

// Function to draw planetary rings
static void drawRings(float innerRadius, float outerRadius) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.8f, 0.8f, 0.8f, 0.5f); // Semi-transparent gray

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= 360; i++) {
        float theta = (float)i * (M_PI / 180.0f);
        float x = cosf(theta);
        float z = sinf(theta);
        glVertex3f(innerRadius * x, 0.0f, innerRadius * z);
        glVertex3f(outerRadius * x, 0.0f, outerRadius * z);
    }
    glEnd();

    glDisable(GL_BLEND);
}

// Function to render bitmap text in 2D overlay
static void render2DText(const char* text, float x, float y, void* font) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
}

// Function to render the description box with text
static void renderDescriptionBox(const char* text) {
    // Set up orthographic projection
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    int windowWidth = glutGet(GLUT_WINDOW_WIDTH);
    int windowHeight = glutGet(GLUT_WINDOW_HEIGHT);
    gluOrtho2D(0, (GLdouble)windowWidth, 0, (GLdouble)windowHeight);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // Disable lighting and textures for 2D overlay
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    // Draw semi-transparent black rectangle
    glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
    glBegin(GL_QUADS);
    glVertex2f(10.0f, (float)windowHeight - 60.0f);
    glVertex2f(310.0f, (float)windowHeight - 60.0f);
    glVertex2f(310.0f, (float)windowHeight - 10.0f);
    glVertex2f(10.0f, (float)windowHeight - 10.0f);
    glEnd();

    // Render yellow text with a game-like font
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow color
    render2DText(text, 15.0f, (float)windowHeight - 40.0f, GLUT_BITMAP_HELVETICA_18);

    // Re-enable lighting and textures
    glEnable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);

    // Restore projection and modelview matrices
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

// Function to display planet descriptions in a description box
static void displayPlanetDescriptions(void) {
    if (!showDescriptions || focusedPlanet == -1) return;

    // Render the description box with the focused planet's description
    renderDescriptionBox(planetDescriptions[focusedPlanet]);
}

// Function to toggle lighting
static void toggleLightingFunc(int enable) {
    if (enable) {
        glEnable(GL_LIGHTING);
    }
    else {
        glDisable(GL_LIGHTING);
    }
}

// Function to set camera focus on a specific planet
static void setCameraFocus(int planetIndex) {
    if (planetIndex < 0 || planetIndex >= 8) return;

    // Calculate the planet's current position
    float angle = rotationsOrbit[planetIndex] * (M_PI / 180.0f);
    float x = orbits[planetIndex] * cosf(angle);
    float z = orbits[planetIndex] * sinf(angle);
    float y = 0.0f; // Assuming planets are on the same plane

    // Position the camera a certain distance away from the planet
    cameraZoom = -(orbits[planetIndex] + 10.0f); // Increased zoom based on planet's distance
    // No rotation, camera remains fixed
}

// Function to handle keyboard inputs
static void handleKeyboard(unsigned char key, int x, int y) {
    switch (key) {
    case 'g': // Toggle global rotation
    case 'G':
        showGlobalRotation = !showGlobalRotation;
        if (showGlobalRotation) {
            printf("Global rotation enabled.\n");
        }
        else {
            printf("Global rotation disabled.\n");
        }
        break;
    case 't': // Toggle planets' rotation
    case 'T':
        showPlanetRotation = !showPlanetRotation;
        if (showPlanetRotation) {
            printf("Planets' rotation enabled.\n");
        }
        else {
            printf("Planets' rotation disabled.\n");
        }
        break;
    case '+': // Increase speed
        speedStep = (speedStep + 1) % 5;  // Cycle through 0 to 4
        printf("Speed increased to Step %d.\n", speedStep);
        break;
    case '-': // Decrease speed
        speedStep = (speedStep - 1 + 5) % 5;  // Cycle backward through 0 to 4
        printf("Speed decreased to Step %d.\n", speedStep);
        break;
    case 'r': // Reset view
    case 'R':
        globalRotation = 0.0f;
        for (int i = 0; i < 8; i++) {
            rotationsOrbit[i] = 0.0f;
            rotationsAxis[i] = 0.0f;
        }
        moonOrbitAngle = 0.0f;
        sunRotation = 0.0f;
        focusedPlanet = -1; // Clear focus on reset
        cameraZoom = -50.0f; // Reset zoom
        printf("View Reset.\n");
        break;
    case 'p': // Pause/Resume simulation
    case 'P':
        isPaused = !isPaused;
        if (isPaused) {
            printf("Simulation Paused.\n");
        }
        else {
            printf("Simulation Resumed.\n");
        }
        break;
    case 'a': // Toggle asteroid belt
    case 'A':
        showAsteroidBelt = !showAsteroidBelt;
        if (showAsteroidBelt) {
            printf("Asteroid Belt Shown.\n");
        }
        else {
            printf("Asteroid Belt Hidden.\n");
        }
        break;
    case 'l': // Toggle lighting
    case 'L':
        showLighting = !showLighting;
        toggleLightingFunc(showLighting);
        if (showLighting) {
            printf("Lighting Enabled.\n");
        }
        else {
            printf("Lighting Disabled.\n");
        }
        break;
    case 'b': // Toggle background
    case 'B':
        showBackground = !showBackground;
        if (showBackground) {
            printf("Background Enabled.\n");
        }
        else {
            printf("Background Disabled.\n");
        }
        break;
    case 'd': // Toggle planet descriptions
    case 'D':
        showDescriptions = !showDescriptions;
        if (showDescriptions) {
            if (focusedPlanet == -1) {
                focusedPlanet = 0; // Default to first planet
                setCameraFocus(focusedPlanet);
                printf("Planet Descriptions Shown for %s.\n", planetNames[focusedPlanet]);
            }
            else {
                printf("Planet Descriptions Shown for %s.\n", planetNames[focusedPlanet]);
            }
        }
        else {
            printf("Planet Descriptions Hidden.\n");
            focusedPlanet = -1; // Clear focus when descriptions are hidden
        }
        break;
    case 'o': // Toggle orbits
    case 'O':
        showOrbits = !showOrbits;
        if (showOrbits) {
            printf("Orbits Shown.\n");
        }
        else {
            printf("Orbits Hidden.\n");
        }
        break;
    case '1': // Focus on next planet
        if (focusedPlanet == -1) {
            focusedPlanet = 0;
        }
        else {
            focusedPlanet = (focusedPlanet + 1) % 8;
        }
        setCameraFocus(focusedPlanet);
        printf("Focused on %s.\n", planetNames[focusedPlanet]);
        break;
    default:
        break;
    }

    // Adjust speed multiplier based on speedStep
    orbitSpeed = 0.1f + 0.2f * speedStep;

    // Correct printf to ensure type matches format specifier
    printf("Speed Step: %d, Orbit Speed: %.1f\n", speedStep, (double)orbitSpeed);
    glutPostRedisplay();
}

// Function to handle mouse clicks for camera rotation and zooming
static void handleMouse(int button, int state, int x, int y) {
    // Debug print
    printf("Mouse Click: button=%d, state=%d, x=%d, y=%d\n", button, state, x, y);

    if (button == GLUT_LEFT_BUTTON) { // Use left button for camera rotation
        if (state == GLUT_DOWN) {
            isDragging = 1;
            lastMouseX = x;
            lastMouseY = y;
            printf("Left button down. Start dragging.\n");
        }
        else if (state == GLUT_UP) {
            isDragging = 0;
            printf("Left button up. Stop dragging.\n");
        }
    }
    else if (button == 3 && state == GLUT_DOWN) { // Scroll up
        cameraZoom += 1.0f;
        printf("Zoom In: cameraZoom=%.1f\n", (double)cameraZoom);
        glutPostRedisplay();
    }
    else if (button == 4 && state == GLUT_DOWN) { // Scroll down
        cameraZoom -= 1.0f;
        printf("Zoom Out: cameraZoom=%.1f\n", (double)cameraZoom);
        glutPostRedisplay();
    }
}

// Motion function for camera rotation
static void handleMotion(int x, int y) {
    if (isDragging) {
        float deltaX = (float)(x - lastMouseX);
        float deltaY = (float)(y - lastMouseY);
        cameraAngleY += deltaX * 0.3f;
        cameraAngleX += deltaY * 0.3f;
        lastMouseX = x;
        lastMouseY = y;

        // Clamp cameraAngleX to prevent flipping
        if (cameraAngleX > 90.0f) cameraAngleX = 90.0f;
        if (cameraAngleX < -90.0f) cameraAngleX = -90.0f;

        // Debug print
        printf("Mouse Motion: deltaX=%.1f, deltaY=%.1f, cameraAngleX=%.1f, cameraAngleY=%.1f\n", deltaX, deltaY, cameraAngleX, cameraAngleY);

        glutPostRedisplay();
    }
}

// Idle function for animations
static void idleFunc(void) {
    if (!isPaused) {
        // Update global rotation if enabled
        if (showGlobalRotation) {
            globalRotation += (360.0f / SOLAR_YEAR) * orbitSpeed;
            if (globalRotation > 360.0f) globalRotation -= 360.0f;
        }

        // Update orbit angles and planet rotations if enabled
        if (showPlanetRotation) {
            for (int i = 0; i < 8; i++) {
                float year = (i == 0) ? MERCURY_YEAR :
                    (i == 1) ? VENUS_YEAR :
                    (i == 2) ? EARTH_YEAR :
                    (i == 3) ? MARS_YEAR :
                    (i == 4) ? JUPITER_YEAR :
                    (i == 5) ? SATURN_YEAR :
                    (i == 6) ? URANUS_YEAR : NEPTUNE_YEAR;
                rotationsOrbit[i] += (360.0f / (float)year) * orbitSpeed;
                if (rotationsOrbit[i] > 360.0f) rotationsOrbit[i] -= 360.0f;

                // Rotate planet on its axis
                rotationsAxis[i] += (2.0f + i * 0.5f) * orbitSpeed;
                if (rotationsAxis[i] > 360.0f) rotationsAxis[i] -= 360.0f;
            }

            // Update Moon orbit
            moonOrbitAngle += (360.0f / MOON_ORBIT) * orbitSpeed;
            if (moonOrbitAngle > 360.0f) moonOrbitAngle -= 360.0f;
        }

        // Update Sun rotation
        sunRotation += 0.5f * orbitSpeed; // Increased Sun rotation speed
        if (sunRotation > 360.0f) sunRotation -= 360.0f;

        // Update time for star twinkling
        timeValue += 0.01f;
    }
    glutPostRedisplay();
}

// Reshape function
static void reshapeFunc(int w, int h) {
    if (h == 0) h = 1; // Prevent division by zero
    float aspect = (float)w / (float)h;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, aspect, 1.0f, 200.0f);
    glMatrixMode(GL_MODELVIEW);
}

// Initialization function
static void initializeSystem(void) {
    // Enable anti-aliasing
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE); // Normalize normals for accurate lighting

    // Define light properties (Sun as light source)
    GLfloat lightAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    GLfloat lightDiffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat lightSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat lightPosition[] = { 0.0f, 0.0f, 0.0f, 1.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);

    // Define material properties
    GLfloat mat_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat mat_shininess[] = { 50.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Black background

    // Load textures (use relative paths)
    // Ensure that the 'pictures' folder is in the same directory as the executable
    textures[0] = loadTexture("pictures/mercury.bmp");
    textures[1] = loadTexture("pictures/venus.bmp");
    textures[2] = loadTexture("pictures/earth.bmp");
    textures[3] = loadTexture("pictures/mars.bmp");
    textures[4] = loadTexture("pictures/jupiter.bmp");
    textures[5] = loadTexture("pictures/saturn.bmp");
    textures[6] = loadTexture("pictures/uranus.bmp");
    textures[7] = loadTexture("pictures/neptune.bmp");
    textures[8] = loadTexture("pictures/sun.bmp");
    textures[9] = loadTexture("pictures/moon.bmp");
    textures[10] = loadTexture("pictures/milkyway.bmp"); // Background

    if (!textures[0] || !textures[1] || !textures[2] || !textures[3] ||
        !textures[4] || !textures[5] || !textures[6] || !textures[7] ||
        !textures[8] || !textures[9] || !textures[10]) {
        printf("Error: One or more textures failed to load.\n");
        // Optionally exit or handle the error
    }

    // Initialize random positions and sizes for asteroids
    srand((unsigned int)time(NULL));
    for (int i = 0; i < ASTEROID_COUNT; i++) {
        float angle = ((float)(rand() % 360)) * (M_PI / 180.0f);
        float distance = JUPITER_ORBIT + ((float)(rand() % 20) / 10.0f); // Between 15.0f and 17.9f
        float inclination = ((float)((rand() % 10) - 5)) * 2.0f * (M_PI / 180.0f); // ±10 degrees in radians
        asteroidPositions[i][0] = distance * cosf(angle);
        asteroidPositions[i][1] = distance * sinf(inclination);
        asteroidPositions[i][2] = distance * sinf(angle);
        asteroidSizes[i] = 0.02f + ((float)(rand() % 100) / 1000.0f); // 0.02f to 0.12f
    }

    // Initialize random positions and brightness for stars
    for (int i = 0; i < STAR_COUNT; i++) {
        stars[i][0] = ((float)(rand() % 400) - 200.0f) / 10.0f; // Increased spread
        stars[i][1] = ((float)(rand() % 400) - 200.0f) / 10.0f;
        stars[i][2] = ((float)(rand() % 400) - 200.0f) / 10.0f;
        starBrightness[i] = ((float)(rand() % 100) / 100.0f) + 0.5f; // Brightness between 0.5f and 1.5f
    }

    // Create a display list for orbits
    displayListOrbits = glGenLists(1);
    if (displayListOrbits != 0) {
        glNewList(displayListOrbits, GL_COMPILE);
        // Set orbit color to white
        glColor3f(1.0f, 1.0f, 1.0f);
        for (int i = 0; i < 8; ++i) {
            glBegin(GL_LINE_LOOP);
            for (int j = 0; j < 360; j++) {
                float theta = (float)j * (M_PI / 180.0f);
                glVertex3f(orbits[i] * cosf(theta), 0.0f, orbits[i] * sinf(theta));
            }
            glEnd();
        }
        glEndList();
    }

    // Set emissive properties for planets and sun
    glMaterialfv(GL_FRONT, GL_EMISSION, planetEmissive);
}

// Function to display the entire scene
static void displayScene(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Set up the fixed camera using gluLookAt
    gluLookAt(0.0f, 0.0f, cameraZoom,   // Eye position
        0.0f, 0.0f, 0.0f,         // Center position
        0.0f, 1.0f, 0.0f);        // Up vector

    // Apply global rotation if enabled
    if (showGlobalRotation) {
        glRotatef(globalRotation, 0.0f, 1.0f, 0.0f);
    }

    // Apply camera rotation based on mouse
    glRotatef(cameraAngleX, 1.0f, 0.0f, 0.0f);
    glRotatef(cameraAngleY, 0.0f, 1.0f, 0.0f);

    // Draw stars
    drawStars();

    // Draw background if enabled
    if (showBackground && textures[10] != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textures[10]);
        glPushMatrix();
        glColor3f(1.0f, 1.0f, 1.0f); // No darkening
        GLUquadric* quad = gluNewQuadric();
        gluQuadricTexture(quad, GL_TRUE);
        gluQuadricNormals(quad, GLU_SMOOTH);
        gluSphere(quad, 100.0f, 50, 50);
        gluDeleteQuadric(quad);
        glPopMatrix();
        glDisable(GL_TEXTURE_2D);
    }

    // Draw Sun with emissive properties and rotation
    glPushMatrix();
    glRotatef(sunRotation, 0.0f, 1.0f, 0.0f); // Rotate Sun around Y-axis
    drawTexturedSphere(textures[8], SUN_RADIUS, sunEmissive); // Sun
    glPopMatrix();

    // Draw orbits using display list if enabled
    if (showOrbits && displayListOrbits != 0) {
        glCallList(displayListOrbits);
    }

    // Render each planet with emissive properties
    for (int i = 0; i < 8; ++i) {
        glPushMatrix();
        glRotatef(rotationsOrbit[i], 0.0f, 1.0f, 0.0f); // Orbit rotation
        glTranslatef(orbits[i], 0.0f, 0.0f);             // Orbit position

        // Rotate planet on its axis (clockwise self-rotation)
        if (showPlanetRotation) {
            glRotatef(rotationsAxis[i], 0.0f, 1.0f, 0.0f);
        }

        // Draw planet with emissive properties
        drawTexturedSphere(textures[i], radii[i], planetEmissive);

        // Draw rings for Saturn and Uranus
        if (i == 5 || i == 6) { // Saturn or Uranus
            drawRings(radii[i] * 1.2f, radii[i] * 2.0f);
        }

        glPopMatrix();
    }

    // Draw the Earth-Moon system
    glPushMatrix();
    glRotatef(rotationsOrbit[2], 0.0f, 1.0f, 0.0f); // Earth orbit around Sun
    glTranslatef(orbits[2], 0.0f, 0.0f);             // Earth orbit position

    // Rotate Earth on its axis
    if (showPlanetRotation) {
        glRotatef(rotationsAxis[2], 0.0f, 1.0f, 0.0f); // Earth's axis rotation
    }

    // Draw Earth (already drawn in the for loop)

    // Draw the Moon
    glPushMatrix();
    glRotatef(moonOrbitAngle, 0.0f, 1.0f, 0.0f); // Moon orbit around Earth
    glTranslatef(MOON_ORBIT, 0.0f, 0.0f);        // Moon orbit position
    drawTexturedSphere(textures[9], MOON_RADIUS, moonEmissive); // Moon
    glPopMatrix();

    glPopMatrix();

    // Draw the asteroid belt
    drawAsteroidBelt();

    // Display planet descriptions if enabled
    displayPlanetDescriptions();

    glutSwapBuffers();
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    // Enable multisampling for anti-aliasing
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_MULTISAMPLE);
    glutInitWindowSize(1200, 800);
    glutCreateWindow("Solar System Simulation");

    initializeSystem();

    // Register callbacks
    glutDisplayFunc(displayScene);
    glutKeyboardFunc(handleKeyboard);
    glutMouseFunc(handleMouse);
    glutMotionFunc(handleMotion);
    glutIdleFunc(idleFunc);
    glutReshapeFunc(reshapeFunc);

    glutMainLoop();
    return 0;
}
