#include <windows.h>
#include <GL/glut.h>
#include <math.h>

#define pi 3.14159265358979323846

// ANIMATION VARIABLES

GLfloat birdPosition = -1.5f;
GLfloat birdSpeed = 0.009f;

GLfloat carPosition = 1.8f;
GLfloat carSpeed = 0.012f;

GLfloat cloudPosition = 0.0f;
GLfloat cloudSpeed = 0.004f;

GLfloat sunY = 0.72f;
GLfloat sunSpeed = 0.005f;
GLfloat sunDirection = 0.0f;

GLfloat nightFactor = 0.0f;
GLfloat skyBottom[3];
GLfloat skyTop[3];

GLfloat viewWidth = 1.5f;

GLfloat distantBird1Position = -0.34f;
GLfloat distantBird2Position = -0.16f;
GLfloat distantBird1Speed = 0.0065f;
GLfloat distantBird2Speed = 0.0055f;

GLfloat birdWingAngle = 0.0f;
GLfloat birdWingDirection = 1.0f;

GLfloat boatPosition = 1.8f;
GLfloat boatSpeed = 0.012f;

const int leafCount = 45;
GLfloat leafX[leafCount];
GLfloat leafY[leafCount];
GLfloat leafSpeed[leafCount];
GLfloat leafDrift[leafCount];
GLfloat leafAngle[leafCount];
GLfloat leafTurn[leafCount];
int leafColor[leafCount];
int leafRespawnCount[leafCount] = {0};
int fallMode = 0;

int monsoonMode = 0;
const int RAIN_COUNT = 220;
GLfloat rainX[RAIN_COUNT];
GLfloat rainY[RAIN_COUNT];
GLfloat rainSpeed[RAIN_COUNT];

int winterMode = 0;
const int SNOW_COUNT = 180;
GLfloat snowX[SNOW_COUNT];
GLfloat snowY[SNOW_COUNT];
GLfloat snowSpeed[SNOW_COUNT];
GLfloat snowSize[SNOW_COUNT];

int springMode = 0;
GLfloat butterflyPosition = -1.4f;
GLfloat butterflySpeed = 0.008f;
GLfloat butterflyWingAngle = 0.0f;

void initializeLeaves();
void initializeRain();
void initializeSnow();

// SOUND
const char* currentSound = NULL;

void updateSound()
{
    const char* wanted;

    if (monsoonMode)
        wanted = "monsoon.wav";
    else if (winterMode)
        wanted = "winter.wav";
    else if (springMode)
        wanted = "spring.wav";
    else
        wanted = (sunY < 0.26f) ? "summer_night.wav" : "summer_day.wav";

    if (wanted == currentSound)
        return;

    currentSound = wanted;

    PlaySoundA(wanted, NULL,
               SND_ASYNC | SND_FILENAME | SND_LOOP | SND_NODEFAULT);
}

// ANIMATION FUNCTIONS

void updateBird(int value)
{
    birdPosition += birdSpeed;

    if (birdPosition > viewWidth + 0.2f)
        birdPosition = -viewWidth - 0.2f;

    distantBird1Position += distantBird1Speed;
    distantBird2Position += distantBird2Speed;

    if (distantBird1Position > viewWidth + 0.15f)
        distantBird1Position = -viewWidth - 0.15f;

    if (distantBird2Position > viewWidth + 0.15f)
        distantBird2Position = -viewWidth - 0.15f;

    birdWingAngle += 2.5f * birdWingDirection;

    if (birdWingAngle >= 18.0f)
        birdWingDirection = -1.0f;
    else if (birdWingAngle <= -18.0f)
        birdWingDirection = 1.0f;

    glutPostRedisplay();
    glutTimerFunc(30, updateBird, 0);
}

void updateButterfly(int value)
{
    if (springMode)
    {
        butterflyPosition += butterflySpeed;
        butterflyWingAngle += 12.0f;

        if (butterflyWingAngle >= 360.0f)
            butterflyWingAngle = 0.0f;

        if (butterflyPosition > viewWidth + 0.2f)
            butterflyPosition = -viewWidth - 0.2f;

        glutPostRedisplay();
    }

    glutTimerFunc(30, updateButterfly, 0);
}

void updateCar(int value)
{
    carPosition -= carSpeed;

    if (carPosition < -viewWidth - 0.5f)
        carPosition = viewWidth + 0.5f;

    glutPostRedisplay();
    glutTimerFunc(30, updateCar, 0);
}

void SpecialInput(int key, int x, int y)
{
    switch (key)
    {
        case GLUT_KEY_UP:
            carSpeed += 0.002f;

            if (carSpeed > 0.05f)
                carSpeed = 0.05f;

            break;

        case GLUT_KEY_DOWN:
            carSpeed -= 0.002f;

            if (carSpeed < 0.0f)
                carSpeed = 0.0f;

            break;
    }

    glutPostRedisplay();
}

void updateCloud(int value)
{
    cloudPosition -= cloudSpeed;

    if (cloudPosition < -viewWidth - 1.3f)
        cloudPosition = viewWidth + 1.3f;

    glutPostRedisplay();
    glutTimerFunc(40, updateCloud, 0);
}

void updateBoat(int value)
{
    boatPosition += boatSpeed;

    if (boatPosition > viewWidth + 0.5f)
        boatPosition = -viewWidth - 0.5f;

    glutPostRedisplay();
    glutTimerFunc(30, updateBoat, 0);
}

void updateSun(int value)
{
    if (sunDirection > 0.0f)
    {
        sunY += sunSpeed;

        if (sunY >= 0.72f)
        {
            sunY = 0.72f;
            sunDirection = 0.0f;
        }
    }
    else if (sunDirection < 0.0f)
    {
        sunY -= sunSpeed;

        if (sunY <= -0.20f)
        {
            sunY = -0.20f;
            sunDirection = 0.0f;
        }
    }

    updateSound();

    glutPostRedisplay();
    glutTimerFunc(30, updateSun, 0);
}

// KEYS: W/S sun, U summer, F fall, M monsoon, N winter, P spring
void handleKeypress(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 'w':
        case 'W':
            sunDirection = 1.0f;
            break;

        case 's':
        case 'S':
            sunDirection = -1.0f;
            break;

        case 'u':
        case 'U':
            fallMode = 0;
            monsoonMode = 0;
            winterMode = 0;
            springMode = 0;
            break;

        case 'f':
        case 'F':
            fallMode = !fallMode;

            if (fallMode)
            {
                monsoonMode = 0;
                winterMode = 0;
                springMode = 0;
                initializeLeaves();
            }
            break;

        case 'm':
        case 'M':
            monsoonMode = !monsoonMode;

            if (monsoonMode)
            {
                fallMode = 0;
                winterMode = 0;
                springMode = 0;
                initializeRain();
            }
            break;

        case 'n':
        case 'N':
            winterMode = !winterMode;

            if (winterMode)
            {
                fallMode = 0;
                monsoonMode = 0;
                springMode = 0;
                initializeSnow();
            }
            break;

        case 'p':
        case 'P':
            springMode = !springMode;

            if (springMode)
            {
                fallMode = 0;
                monsoonMode = 0;
                winterMode = 0;
                butterflyPosition = -viewWidth - 0.2f;
                butterflyWingAngle = 0.0f;
            }
            break;
    }

    updateSound();
    glutPostRedisplay();
}

void handleMouse(int button, int state, int x, int y)
{
    if (state == GLUT_DOWN)
    {
        if (button == GLUT_LEFT_BUTTON)
        {
            boatSpeed += 0.002f;

            if (boatSpeed > 0.05f)
                boatSpeed = 0.05f;
        }
        else if (button == GLUT_RIGHT_BUTTON)
        {
            boatSpeed -= 0.002f;

            if (boatSpeed < 0.0f)
                boatSpeed = 0.0f;
        }

        glutPostRedisplay();
    }
}

// BASIC SHAPES

void drawQuad(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void drawTriangle(float x1, float y1,
                  float x2, float y2,
                  float x3, float y3)
{
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}

void drawCircle(float x, float y, float radius)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (int j = 0; j <= 100; j++)
    {
        float angle = 2 * pi * j / 100;
        glVertex2f(x + radius * cos(angle),
                   y + radius * sin(angle));
    }

    glEnd();
}

void drawEllipse(float x, float y, float radiusX, float radiusY)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(radiusX, radiusY, 1.0f);
    drawCircle(0.0f, 0.0f, 1.0f);
    glPopMatrix();
}

// SCENERY

void drawSky()
{
    if (springMode)
    {
        nightFactor = (0.72f - sunY) / 0.92f;
        if (nightFactor < 0.0f) nightFactor = 0.0f;
        if (nightFactor > 1.0f) nightFactor = 1.0f;

        float springDayBottom[3] = {115, 195, 240};
        float springDayTop[3] = {205, 235, 250};
        float springSunsetBottom[3] = {243, 161, 113};
        float springSunsetTop[3] = {172, 129, 166};
        float springNightBottom[3] = {15, 36, 66};
        float springNightTop[3] = {27, 59, 91};
        float t;

        if (nightFactor <= 0.5f)
        {
            t = nightFactor * 2.0f;
            for (int i = 0; i < 3; i++)
            {
                skyBottom[i] = springDayBottom[i] +
                    (springSunsetBottom[i] - springDayBottom[i]) * t;
                skyTop[i] = springDayTop[i] +
                    (springSunsetTop[i] - springDayTop[i]) * t;
            }
        }
        else
        {
            t = (nightFactor - 0.5f) * 2.0f;
            for (int i = 0; i < 3; i++)
            {
                skyBottom[i] = springSunsetBottom[i] +
                    (springNightBottom[i] - springSunsetBottom[i]) * t;
                skyTop[i] = springSunsetTop[i] +
                    (springNightTop[i] - springSunsetTop[i]) * t;
            }
        }

        glBegin(GL_QUADS);
        glColor3f(skyBottom[0] / 255.0f, skyBottom[1] / 255.0f, skyBottom[2] / 255.0f);
        glVertex2f(-viewWidth, -1.0f);
        glVertex2f(viewWidth, -1.0f);
        glColor3f(skyTop[0] / 255.0f, skyTop[1] / 255.0f, skyTop[2] / 255.0f);
        glVertex2f(viewWidth, 1.0f);
        glVertex2f(-viewWidth, 1.0f);
        glEnd();
        return;
    }

    if (monsoonMode)
    {
        nightFactor = (0.72f - sunY) / 0.92f;
        if (nightFactor < 0.0f) nightFactor = 0.0f;
        if (nightFactor > 1.0f) nightFactor = 1.0f;

        float dim = 1.0f - 0.70f * nightFactor;

        skyBottom[0] = 93.0f * dim;
        skyBottom[1] = 125.0f * dim;
        skyBottom[2] = 148.0f * dim;
        skyTop[0] = 35.0f * dim;
        skyTop[1] = 52.0f * dim;
        skyTop[2] = 73.0f * dim;

        glBegin(GL_QUADS);
        glColor3f(skyBottom[0] / 255.0f,
                  skyBottom[1] / 255.0f,
                  skyBottom[2] / 255.0f);
        glVertex2f(-viewWidth, -1.0f);
        glVertex2f(viewWidth, -1.0f);

        glColor3f(skyTop[0] / 255.0f,
                  skyTop[1] / 255.0f,
                  skyTop[2] / 255.0f);
        glVertex2f(viewWidth, 1.0f);
        glVertex2f(-viewWidth, 1.0f);
        glEnd();
        return;
    }

    if (winterMode)
    {
        nightFactor = (0.72f - sunY) / 0.92f;

        if (nightFactor < 0.0f)
            nightFactor = 0.0f;
        if (nightFactor > 1.0f)
            nightFactor = 1.0f;

        float winterDayBottom[3] = {73, 119, 162};
        float winterDayTop[3] = {178, 211, 232};
        float winterSunsetBottom[3] = {104, 133, 163};
        float winterSunsetTop[3] = {115, 145, 177};
        float winterNightBottom[3] = {12, 28, 52};
        float winterNightTop[3] = {22, 46, 75};

        float t;
        if (nightFactor <= 0.5f)
        {
            t = nightFactor * 2.0f;
            for (int i = 0; i < 3; i++)
            {
                skyBottom[i] = winterDayBottom[i] +
                    (winterSunsetBottom[i] - winterDayBottom[i]) * t;
                skyTop[i] = winterDayTop[i] +
                    (winterSunsetTop[i] - winterDayTop[i]) * t;
            }
        }
        else
        {
            t = (nightFactor - 0.5f) * 2.0f;
            for (int i = 0; i < 3; i++)
            {
                skyBottom[i] = winterSunsetBottom[i] +
                    (winterNightBottom[i] - winterSunsetBottom[i]) * t;
                skyTop[i] = winterSunsetTop[i] +
                    (winterNightTop[i] - winterSunsetTop[i]) * t;
            }
        }

        glBegin(GL_QUADS);
        glColor3f(skyBottom[0] / 255.0f, skyBottom[1] / 255.0f, skyBottom[2] / 255.0f);
        glVertex2f(-viewWidth, -1.0f);
        glVertex2f(viewWidth, -1.0f);
        glColor3f(skyTop[0] / 255.0f, skyTop[1] / 255.0f, skyTop[2] / 255.0f);
        glVertex2f(viewWidth, 1.0f);
        glVertex2f(-viewWidth, 1.0f);
        glEnd();
        return;
    }

    nightFactor = (0.72f - sunY) / 0.92f;

    if (nightFactor < 0.0f)
        nightFactor = 0.0f;

    if (nightFactor > 1.0f)
        nightFactor = 1.0f;

    float dayBottom[3];
    float dayTop[3];
    float sunsetBottom[3];
    float sunsetTop[3];
    float nightBottom[3];
    float nightTop[3];

    if (fallMode)
    {
        float autumnDayBottom[3] = {184, 82, 48};
        float autumnDayTop[3] = {255, 184, 105};
        float autumnSunsetBottom[3] = {190, 78, 54};
        float autumnSunsetTop[3] = {145, 76, 83};
        float autumnNightBottom[3] = {18, 17, 31};
        float autumnNightTop[3] = {43, 27, 43};

        for (int i = 0; i < 3; i++)
        {
            dayBottom[i] = autumnDayBottom[i];
            dayTop[i] = autumnDayTop[i];
            sunsetBottom[i] = autumnSunsetBottom[i];
            sunsetTop[i] = autumnSunsetTop[i];
            nightBottom[i] = autumnNightBottom[i];
            nightTop[i] = autumnNightTop[i];
        }
    }
    else
    {
        float normalDayBottom[3] = {75, 165, 225};
        float normalDayTop[3] = {160, 220, 248};
        float normalSunsetBottom[3] = {235, 120, 75};
        float normalSunsetTop[3] = {135, 85, 145};
        float normalNightBottom[3] = {10, 18, 42};
        float normalNightTop[3] = {20, 30, 65};

        for (int i = 0; i < 3; i++)
        {
            dayBottom[i] = normalDayBottom[i];
            dayTop[i] = normalDayTop[i];
            sunsetBottom[i] = normalSunsetBottom[i];
            sunsetTop[i] = normalSunsetTop[i];
            nightBottom[i] = normalNightBottom[i];
            nightTop[i] = normalNightTop[i];
        }
    }

    float t;

    if (nightFactor <= 0.5f)
    {
        t = nightFactor * 2.0f;

        for (int i = 0; i < 3; i++)
        {
            skyBottom[i] = dayBottom[i] +
                (sunsetBottom[i] - dayBottom[i]) * t;

            skyTop[i] = dayTop[i] +
                (sunsetTop[i] - dayTop[i]) * t;
        }
    }
    else
    {
        t = (nightFactor - 0.5f) * 2.0f;

        for (int i = 0; i < 3; i++)
        {
            skyBottom[i] = sunsetBottom[i] +
                (nightBottom[i] - sunsetBottom[i]) * t;

            skyTop[i] = sunsetTop[i] +
                (nightTop[i] - sunsetTop[i]) * t;
        }
    }

    glBegin(GL_QUADS);

    glColor3f(skyBottom[0] / 255.0f,
              skyBottom[1] / 255.0f,
              skyBottom[2] / 255.0f);

    glVertex2f(-viewWidth, -1.0f);
    glVertex2f(viewWidth, -1.0f);

    glColor3f(skyTop[0] / 255.0f,
              skyTop[1] / 255.0f,
              skyTop[2] / 255.0f);

    glVertex2f(viewWidth, 1.0f);
    glVertex2f(-viewWidth, 1.0f);

    glEnd();
}

void drawSun()
{
    if (winterMode)
        glColor3ub(247, 238, 190);
    else if (springMode)
        glColor3ub(255, 235, 165);
    else if (fallMode)
        glColor3ub(255, 205, 125);
    else
        glColor3ub(255, 232, 145);
    drawCircle(0.88f, sunY, 0.19f);

    if (winterMode)
        glColor3ub(238, 232, 198);
    else if (springMode)
        glColor3ub(255, 220, 90);
    else if (fallMode)
        glColor3ub(255, 190, 75);
    else
        glColor3ub(255, 220, 80);
    glLineWidth(3.0f);

    glBegin(GL_LINES);

    for (int j = 0; j < 12; j++)
    {
        float angle = 2 * pi * j / 12;
        float x1 = 0.88f + 0.20f * cos(angle);
        float y1 = sunY + 0.20f * sin(angle);
        float x2 = 0.88f + 0.25f * cos(angle);
        float y2 = sunY + 0.25f * sin(angle);

        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    }

    glEnd();

    if (winterMode)
        glColor3ub(247, 238, 190);
    else if (springMode)
        glColor3ub(255, 195, 65);
    else if (fallMode)
        glColor3ub(235, 135, 45);
    else
        glColor3ub(255, 190, 45);
    drawCircle(0.88f, sunY, 0.15f);

    if (winterMode)
        glColor3ub(255, 248, 219);
    else if (springMode)
        glColor3ub(255, 230, 135);
    else if (fallMode)
        glColor3ub(255, 205, 105);
    else
        glColor3ub(255, 225, 120);
    drawCircle(0.88f, sunY, 0.115f);
}

void drawMoon()
{
    float moonVisibility = (nightFactor - 0.20f) / 0.80f;

    if (moonVisibility < 0.0f)
        moonVisibility = 0.0f;

    if (moonVisibility > 1.0f)
        moonVisibility = 1.0f;

    if (moonVisibility <= 0.0f)
        return;

    float ratio = (0.62f + 1.0f) / 2.0f;

    float bgR = skyBottom[0] +
        (skyTop[0] - skyBottom[0]) * ratio;

    float bgG = skyBottom[1] +
        (skyTop[1] - skyBottom[1]) * ratio;

    float bgB = skyBottom[2] +
        (skyTop[2] - skyBottom[2]) * ratio;

    float moonR = bgR + (235.0f - bgR) * moonVisibility;
    float moonG = bgG + (240.0f - bgG) * moonVisibility;
    float moonB = bgB + (220.0f - bgB) * moonVisibility;

    glColor3f(moonR / 255.0f,
              moonG / 255.0f,
              moonB / 255.0f);

    drawCircle(-0.88f, 0.62f, 0.09f);

    float craterR = bgR + (165.0f - bgR) * moonVisibility;
    float craterG = bgG + (175.0f - bgG) * moonVisibility;
    float craterB = bgB + (170.0f - bgB) * moonVisibility;

    glColor3f(craterR / 255.0f,
              craterG / 255.0f,
              craterB / 255.0f);

    drawCircle(-0.91f, 0.65f, 0.018f);
    drawCircle(-0.85f, 0.61f, 0.013f);
    drawCircle(-0.89f, 0.58f, 0.010f);
}

void drawCloud(float x, float y, float s)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(s, s, 1.0f);

    if (monsoonMode)
        glColor3ub(48, 61, 75);
    else if (winterMode)
        glColor3ub(216, 229, 237);
    else if (springMode)
        glColor3ub(235, 247, 252);
    else if (fallMode)
        glColor3ub(232, 178, 137);
    else
        glColor3ub(225, 239, 247);
    drawQuad(-0.17f, -0.065f, 0.18f, 0.025f);

    if (monsoonMode)
        glColor3ub(62, 76, 91);
    else if (winterMode)
        glColor3ub(239, 245, 248);
    else if (springMode)
        glColor3ub(255, 255, 255);
    else if (fallMode)
        glColor3ub(255, 220, 183);
    else
        glColor3ub(255, 255, 255);
    drawCircle(-0.12f, 0.0f, 0.09f);
    drawCircle(0.0f, 0.055f, 0.12f);
    drawCircle(0.13f, 0.0f, 0.09f);

    if (monsoonMode)
    {
        glColor3ub(83, 98, 112);
        drawCircle(-0.04f, 0.10f, 0.065f);
        drawCircle(0.10f, 0.085f, 0.060f);
    }

    glPopMatrix();
}

void drawClouds()
{
    glPushMatrix();
    glTranslatef(cloudPosition, 0.0f, 0.0f);

    drawCloud(-1.05f, 0.73f, 1.0f);
    drawCloud(-0.10f, 0.83f, 0.85f);
    drawCloud(0.85f, 0.62f, 1.0f);

    glPopMatrix();
}

void drawHills()
{
    if (monsoonMode)
        glColor3ub(91, 135, 128);
    else if (winterMode)
        glColor3ub(113, 151, 177);
    else if (springMode)
        glColor3ub(145, 190, 125);
    else if (fallMode)
        glColor3ub(174, 99, 57);
    else
        glColor3ub(119, 180, 125);
    glBegin(GL_POLYGON);

    glVertex2f(-viewWidth, -0.30f);
    glVertex2f(-viewWidth, 0.05f);
    glVertex2f(-1.05f, 0.30f);
    glVertex2f(-0.72f, 0.08f);
    glVertex2f(-0.35f, 0.31f);
    glVertex2f(0.05f, 0.05f);
    glVertex2f(0.45f, 0.25f);
    glVertex2f(0.80f, 0.02f);
    glVertex2f(1.15f, 0.25f);
    glVertex2f(viewWidth, 0.08f);
    glVertex2f(viewWidth, -0.30f);

    glEnd();

    if (winterMode)
    {
        glColor3ub(245, 249, 251);
        drawTriangle(-1.05f, 0.30f, -1.17f, 0.14f, -0.93f, 0.15f);
        drawTriangle(-0.35f, 0.31f, -0.49f, 0.14f, -0.21f, 0.15f);
        drawTriangle(0.45f, 0.25f, 0.32f, 0.11f, 0.59f, 0.12f);
        drawTriangle(1.15f, 0.25f, 1.02f, 0.11f, 1.29f, 0.12f);
    }

    if (monsoonMode)
        glColor3ub(48, 104, 82);
    else if (winterMode)
        glColor3ub(91, 132, 156);
    else if (springMode)
        glColor3ub(90, 160, 90);
    else if (fallMode)
        glColor3ub(190, 119, 58);
    else
        glColor3ub(70, 151, 83);
    glBegin(GL_POLYGON);

    glVertex2f(-viewWidth, -0.43f);
    glVertex2f(-viewWidth, -0.08f);
    glVertex2f(-1.10f, 0.05f);
    glVertex2f(-0.72f, -0.15f);
    glVertex2f(-0.35f, 0.08f);
    glVertex2f(0.0f, -0.10f);
    glVertex2f(0.45f, 0.04f);
    glVertex2f(0.80f, -0.12f);
    glVertex2f(1.15f, 0.06f);
    glVertex2f(viewWidth, -0.08f);
    glVertex2f(viewWidth, -0.43f);

    glEnd();
}

void drawLand()
{
    if (monsoonMode)
        glColor3ub(63, 119, 69);
    else if (winterMode)
        glColor3ub(218, 233, 242);
    else if (springMode)
        glColor3ub(105, 180, 75);
    else if (fallMode)
        glColor3ub(151, 119, 57);
    else
        glColor3ub(96, 172, 68);
    drawQuad(-viewWidth, -0.65f, viewWidth, -0.35f);

    if (monsoonMode)
        glColor3ub(83, 137, 105);
    else if (winterMode)
        glColor3ub(207, 226, 237);
    else if (springMode)
        glColor3ub(145, 200, 90);
    else if (fallMode)
        glColor3ub(190, 145, 65);
    else
        glColor3ub(137, 194, 82);
    drawQuad(-viewWidth, -0.53f, viewWidth, -0.43f);

    if (monsoonMode)
        glColor3ub(49, 98, 78);
    else if (winterMode)
        glColor3ub(151, 183, 199);
    else if (springMode)
        glColor3ub(75, 145, 60);
    else if (fallMode)
        glColor3ub(116, 83, 42);
    else
        glColor3ub(73, 137, 49);
    glLineWidth(2.0f);
    glBegin(GL_LINES);

    glVertex2f(-viewWidth, -0.48f);
    glVertex2f(viewWidth, -0.48f);
    glVertex2f(-viewWidth, -0.57f);
    glVertex2f(viewWidth, -0.57f);

    glEnd();

    if (monsoonMode)
        glColor3ub(145, 183, 169);
    else if (winterMode)
        glColor3ub(245, 249, 251);
    else if (springMode)
        glColor3ub(185, 218, 113);
    else if (fallMode)
        glColor3ub(222, 177, 91);
    else
        glColor3ub(185, 218, 113);
    glLineWidth(1.5f);
    glBegin(GL_LINES);

    for (float x = -1.35f; x < viewWidth; x += 0.22f)
    {
        glVertex2f(x, -0.55f);
        glVertex2f(x + 0.12f, -0.50f);
        glVertex2f(x, -0.49f);
        glVertex2f(x + 0.12f, -0.44f);
    }

    glEnd();
}

void drawBlossom(float x, float y, int blossomR, int blossomG, int blossomB)
{
    glColor3ub(blossomR, blossomG, blossomB);
    for (int j = 0; j < 5; j++)
    {
        float angle = 2.0f * pi * j / 5.0f;
        drawCircle(x + 0.022f * cos(angle),
                   y + 0.022f * sin(angle), 0.018f);
    }

    glColor3ub(255, 220, 70);
    drawCircle(x, y, 0.010f);
}

void drawTree(float x, float baseY, float s)
{
    glPushMatrix();
    glTranslatef(x, baseY, 0.0f);
    glScalef(s, s, 1.0f);

    glColor3ub(105, 58, 30);
    glBegin(GL_POLYGON);

    glVertex2f(-0.055f, 0.0f);
    glVertex2f(0.055f, 0.0f);
    glVertex2f(0.035f, 0.43f);
    glVertex2f(-0.035f, 0.43f);

    glEnd();

    glColor3ub(105, 58, 30);
    glLineWidth(5.0f);
    glBegin(GL_LINES);

    glVertex2f(0.0f, 0.30f);
    glVertex2f(-0.15f, 0.48f);
    glVertex2f(0.0f, 0.32f);
    glVertex2f(0.15f, 0.49f);

    glEnd();

    if (winterMode)
    {
        glColor3ub(46, 83, 91);
        drawCircle(0.0f, 0.62f, 0.23f);
        drawCircle(-0.17f, 0.48f, 0.18f);
        drawCircle(0.17f, 0.48f, 0.18f);

        glColor3ub(70, 112, 123);
        drawCircle(-0.07f, 0.65f, 0.15f);
        drawCircle(0.13f, 0.57f, 0.14f);

        glColor3ub(246, 250, 252);
        drawEllipse(-0.04f, 0.80f, 0.16f, 0.035f);
        drawEllipse(-0.19f, 0.61f, 0.12f, 0.028f);
        drawEllipse(0.15f, 0.61f, 0.12f, 0.028f);
    }
    else if (monsoonMode)
    {
        glColor3ub(24, 82, 52);
        drawCircle(0.0f, 0.62f, 0.23f);
        drawCircle(-0.17f, 0.48f, 0.18f);
        drawCircle(0.17f, 0.48f, 0.18f);

        glColor3ub(43, 119, 65);
        drawCircle(-0.07f, 0.65f, 0.15f);
        drawCircle(0.13f, 0.57f, 0.14f);
    }
    else if (fallMode)
    {
        glColor3ub(202, 80, 35);
        drawCircle(0.0f, 0.62f, 0.23f);
        drawCircle(-0.17f, 0.48f, 0.18f);
        drawCircle(0.17f, 0.48f, 0.18f);

        glColor3ub(224, 137, 35);
        drawCircle(-0.07f, 0.65f, 0.15f);
        drawCircle(0.13f, 0.57f, 0.14f);

        glColor3ub(174, 58, 35);
        drawCircle(0.05f, 0.52f, 0.075f);
    }
    else if (springMode)
    {
        glColor3ub(70, 145, 65);
        drawCircle(0.0f, 0.62f, 0.23f);
        drawCircle(-0.17f, 0.48f, 0.18f);
        drawCircle(0.17f, 0.48f, 0.18f);

        glColor3ub(100, 175, 75);
        drawCircle(-0.07f, 0.65f, 0.15f);
        drawCircle(0.13f, 0.57f, 0.14f);

        drawBlossom(-0.17f, 0.55f, 255, 115, 165);
        drawBlossom(-0.07f, 0.72f, 255, 165, 65);
        drawBlossom(0.10f, 0.59f, 245, 105, 145);
        drawBlossom(0.13f, 0.76f, 255, 115, 165);
        drawBlossom(-0.02f, 0.83f, 255, 205, 90);
        drawBlossom(-0.25f, 0.64f, 245, 105, 145);
        drawBlossom(0.25f, 0.65f, 255, 165, 65);
    }
    else
    {
        glColor3ub(35, 120, 45);
        drawCircle(0.0f, 0.62f, 0.23f);
        drawCircle(-0.17f, 0.48f, 0.18f);
        drawCircle(0.17f, 0.48f, 0.18f);

        glColor3ub(72, 160, 62);
        drawCircle(-0.07f, 0.65f, 0.15f);
        drawCircle(0.13f, 0.57f, 0.14f);
    }

    glPopMatrix();
}

void drawHouse(float x, float baseY, float s,
               int roofR, int roofG, int roofB)
{
    glPushMatrix();
    glTranslatef(x, baseY, 0.0f);
    glScalef(s, s, 1.0f);

    if (monsoonMode)
        glColor3ub(190, 174, 145);
    else if (winterMode)
        glColor3ub(210, 207, 196);
    else if (springMode)
        glColor3ub(240, 215, 165);
    else if (fallMode)
        glColor3ub(226, 184, 126);
    else
        glColor3ub(232, 203, 151);
    drawQuad(-0.25f, 0.0f, 0.25f, 0.29f);

    if (monsoonMode)
        glColor3ub(82, 78, 68);
    else if (winterMode)
        glColor3ub(105, 116, 123);
    else if (springMode)
        glColor3ub(125, 80, 45);
    else if (fallMode)
        glColor3ub(105, 57, 38);
    else
        glColor3ub(125, 80, 45);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);

    glVertex2f(-0.25f, 0.0f);
    glVertex2f(0.25f, 0.0f);
    glVertex2f(0.25f, 0.29f);
    glVertex2f(-0.25f, 0.29f);

    glEnd();

    if (monsoonMode)
        glColor3ub(73, 87, 96);
    else if (winterMode)
        glColor3ub(91, 111, 126);
    else if (springMode)
        glColor3ub(155, 65, 45);
    else if (fallMode)
        glColor3ub(139, 48, 34);
    else
        glColor3ub(roofR, roofG, roofB);
    drawTriangle(-0.31f, 0.28f,
                 0.0f, 0.55f,
                 0.31f, 0.28f);

    if (monsoonMode)
        glColor3ub(48, 58, 65);
    else if (fallMode)
        glColor3ub(80, 39, 30);
    else
        glColor3ub(90, 40, 25);
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);

    glVertex2f(-0.31f, 0.28f);
    glVertex2f(0.0f, 0.55f);
    glVertex2f(0.31f, 0.28f);

    glEnd();

    if (winterMode)
    {
        glColor3ub(249, 251, 252);
        glLineWidth(5.0f);
        glBegin(GL_LINES);
        glVertex2f(-0.30f, 0.30f);
        glVertex2f(0.0f, 0.55f);
        glVertex2f(0.0f, 0.55f);
        glVertex2f(0.30f, 0.30f);
        glEnd();
        glColor3ub(220, 235, 243);
        drawTriangle(-0.18f, 0.39f, 0.0f, 0.53f, 0.18f, 0.39f);
    }

    glColor3ub(100, 55, 30);
    drawQuad(-0.055f, 0.0f, 0.055f, 0.20f);

    glColor3ub(240, 200, 80);
    drawCircle(0.035f, 0.105f, 0.008f);

    glColor3ub(40, 105, 135);
    drawQuad(-0.21f, 0.13f, -0.10f, 0.23f);

    drawQuad(0.10f, 0.13f, 0.21f, 0.23f);

    glColor3ub(245, 225, 180);
    glLineWidth(2.0f);
    glBegin(GL_LINES);

    glVertex2f(-0.155f, 0.13f);
    glVertex2f(-0.155f, 0.23f);
    glVertex2f(-0.21f, 0.18f);
    glVertex2f(-0.10f, 0.18f);

    glVertex2f(0.155f, 0.13f);
    glVertex2f(0.155f, 0.23f);
    glVertex2f(0.10f, 0.18f);
    glVertex2f(0.21f, 0.18f);

    glEnd();

    glColor3ub(150, 125, 90);
    drawQuad(-0.09f, -0.025f, 0.09f, 0.0f);

    glPopMatrix();
}

void drawBird()
{
    glColor3ub(35, 40, 45);
    glPushMatrix();
    glScalef(1.6f, 0.7f, 1.0f);
    drawCircle(0.0f, 0.0f, 0.045f);
    glPopMatrix();

    drawCircle(0.05f, 0.02f, 0.025f);

    glColor3ub(70, 75, 80);
    glPushMatrix();

    glTranslatef(0.01f, 0.025f, 0.0f);
    glRotatef(birdWingAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-0.01f, -0.025f, 0.0f);

    drawTriangle(-0.02f, 0.015f,
                 0.01f, 0.09f,
                 0.04f, 0.02f);

    glPopMatrix();

    glColor3ub(35, 40, 45);
    drawTriangle(-0.06f, 0.015f,
                 -0.12f, 0.05f,
                 -0.09f, -0.015f);

    glColor3ub(255, 165, 0);
    drawTriangle(0.07f, 0.025f,
                 0.12f, 0.015f,
                 0.07f, 0.005f);
}

void drawFlyingBird()
{
    glPushMatrix();
    glTranslatef(birdPosition, 0.48f, 0.0f);
    drawBird();
    glPopMatrix();
}

void drawDistantBirds()
{
    glPushMatrix();
    glTranslatef(distantBird1Position, 0.64f, 0.0f);
    glScalef(0.42f, 0.42f, 1.0f);
    drawBird();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(distantBird2Position, 0.59f, 0.0f);
    glScalef(0.32f, 0.32f, 1.0f);
    drawBird();
    glPopMatrix();
}

void drawButterfly()
{
    float wingScale = 0.45f + 0.55f *
        fabs(sin(butterflyWingAngle * pi / 180.0f));

    glPushMatrix();
    glScalef(1.0f, wingScale, 1.0f);
    glColor3ub(245, 90, 150);
    drawEllipse(-0.055f, 0.025f, 0.055f, 0.045f);
    drawEllipse(-0.045f, -0.035f, 0.040f, 0.032f);

    glColor3ub(255, 180, 55);
    drawEllipse(0.055f, 0.025f, 0.055f, 0.045f);
    drawEllipse(0.045f, -0.035f, 0.040f, 0.032f);
    glPopMatrix();

    glColor3ub(55, 45, 50);
    drawQuad(-0.012f, -0.06f, 0.012f, 0.065f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    glVertex2f(-0.005f, 0.055f);
    glVertex2f(-0.035f, 0.095f);
    glVertex2f(0.005f, 0.055f);
    glVertex2f(0.035f, 0.095f);
    glEnd();
}

void drawFlyingButterflies()
{
    if (!springMode)
        return;

    glPushMatrix();
    glTranslatef(butterflyPosition,
                 0.10f + 0.08f * sin(butterflyPosition * 3.0f), 0.0f);
    drawButterfly();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-butterflyPosition * 0.55f,
                 -0.25f + 0.05f * cos(butterflyPosition * 2.0f), 0.0f);
    glScalef(0.70f, 0.70f, 1.0f);
    drawButterfly();
    glPopMatrix();
}

void drawRiver()
{
    glBegin(GL_QUADS);

    if (monsoonMode)
        glColor3ub(26, 79, 105);
    else if (winterMode)
        glColor3ub(115, 166, 194);
    else if (springMode)
        glColor3ub(42, 137, 190);
    else if (fallMode)
        glColor3ub(39, 105, 151);
    else
        glColor3ub(35, 125, 195);
    glVertex2f(-viewWidth, -1.0f);
    glVertex2f(viewWidth, -1.0f);

    if (monsoonMode)
        glColor3ub(56, 125, 145);
    else if (winterMode)
        glColor3ub(190, 220, 235);
    else if (springMode)
        glColor3ub(90, 190, 225);
    else if (fallMode)
        glColor3ub(82, 145, 174);
    else
        glColor3ub(65, 175, 220);
    glVertex2f(viewWidth, -0.86f);
    glVertex2f(-viewWidth, -0.86f);

    glEnd();

    if (monsoonMode)
        glColor3ub(159, 198, 202);
    else if (winterMode)
        glColor3ub(229, 243, 249);
    else if (springMode)
        glColor3ub(190, 235, 245);
    else if (fallMode)
        glColor3ub(190, 194, 172);
    else
        glColor3ub(175, 225, 242);
    glLineWidth(2.0f);
    glBegin(GL_LINES);

    glVertex2f(-1.30f, -0.92f);
    glVertex2f(-1.10f, -0.92f);
    glVertex2f(-0.85f, -0.96f);
    glVertex2f(-0.58f, -0.96f);
    glVertex2f(-0.20f, -0.90f);
    glVertex2f(0.08f, -0.90f);
    glVertex2f(0.40f, -0.95f);
    glVertex2f(0.67f, -0.95f);
    glVertex2f(1.00f, -0.91f);
    glVertex2f(1.25f, -0.91f);

    glEnd();
}

void drawBridge()
{
    glColor3ub(105, 65, 35);
    drawQuad(-0.32f, -0.94f, -0.29f, -0.83f);
    drawQuad(0.28f, -0.94f, 0.31f, -0.83f);

    glColor3ub(145, 91, 48);
    drawQuad(-0.40f, -0.86f, 0.40f, -0.82f);

    glColor3ub(95, 59, 34);
    glLineWidth(1.0f);
    glBegin(GL_LINES);

    for (float x = -0.35f; x <= 0.35f; x += 0.10f)
    {
        glVertex2f(x, -0.86f);
        glVertex2f(x, -0.82f);
    }

    glEnd();

    glColor3ub(110, 65, 35);
    glLineWidth(3.0f);
    glBegin(GL_LINES);

    glVertex2f(-0.39f, -0.82f);
    glVertex2f(0.39f, -0.78f);
    glVertex2f(-0.39f, -0.88f);
    glVertex2f(0.39f, -0.84f);

    glEnd();

    if (winterMode)
    {
        glColor3ub(246, 250, 252);
        glLineWidth(4.0f);
        glBegin(GL_LINES);
        glVertex2f(-0.40f, -0.82f);
        glVertex2f(0.40f, -0.82f);
        glVertex2f(-0.39f, -0.82f);
        glVertex2f(0.39f, -0.78f);
        glEnd();
    }

    glBegin(GL_LINES);

    for (float x = -0.38f; x <= 0.38f; x += 0.13f)
    {
        glVertex2f(x, -0.87f);
        glVertex2f(x, -0.79f);
    }

    glEnd();
}

void drawBoat()
{
    glPushMatrix();

    glTranslatef(boatPosition + 0.815f, 0.0f, 0.0f);

    glScalef(-1.0f, 1.0f, 1.0f);

    glColor3ub(175, 225, 242);
    glLineWidth(1.5f);
    glBegin(GL_LINES);

    glVertex2f(0.52f, -0.93f);
    glVertex2f(0.63f, -0.93f);
    glVertex2f(0.55f, -0.95f);
    glVertex2f(0.65f, -0.95f);

    glEnd();

    glColor3ub(115, 55, 25);
    glBegin(GL_POLYGON);

    glVertex2f(0.65f, -0.91f);
    glVertex2f(0.98f, -0.91f);
    glVertex2f(0.91f, -0.95f);
    glVertex2f(0.73f, -0.95f);

    glEnd();

    glColor3ub(190, 120, 55);
    glLineWidth(2.0f);
    glBegin(GL_LINES);

    glVertex2f(0.65f, -0.91f);
    glVertex2f(0.98f, -0.91f);

    glEnd();

    glColor3ub(80, 50, 25);
    glLineWidth(2.0f);
    glBegin(GL_LINES);

    glVertex2f(0.81f, -0.91f);
    glVertex2f(0.81f, -0.78f);

    glEnd();

    glColor3ub(245, 235, 195);
    drawTriangle(0.82f, -0.79f,
                 0.82f, -0.90f,
                 0.94f, -0.90f);

    glPopMatrix();
}

void drawRoad()
{
    if (monsoonMode)
        glColor3ub(58, 72, 76);
    else if (winterMode)
        glColor3ub(119, 145, 160);
    else if (fallMode)
        glColor3ub(105, 77, 58);
    else
        glColor3ub(95, 90, 80);
    drawQuad(-viewWidth, -0.78f, viewWidth, -0.63f);

    if (monsoonMode)
        glColor3ub(112, 143, 148);
    else if (winterMode)
        glColor3ub(239, 247, 251);
    else if (fallMode)
        glColor3ub(218, 174, 111);
    else
        glColor3ub(225, 210, 160);
    drawQuad(-viewWidth, -0.65f, viewWidth, -0.635f);
    drawQuad(-viewWidth, -0.775f, viewWidth, -0.76f);

    if (monsoonMode)
        glColor3ub(158, 184, 190);
    else if (winterMode)
        glColor3ub(231, 243, 249);
    else if (fallMode)
        glColor3ub(239, 202, 139);
    else
        glColor3ub(245, 240, 215);
    glLineWidth(3.0f);
    glBegin(GL_LINES);

    for (float x = -viewWidth; x < viewWidth; x += 0.40f)
    {
        glVertex2f(x, -0.705f);
        glVertex2f(x + 0.20f, -0.705f);
    }

    glEnd();

    if (monsoonMode)
    {
        glColor3ub(105, 145, 153);
        drawEllipse(-0.82f, -0.735f, 0.10f, 0.009f);
        drawEllipse(-0.20f, -0.755f, 0.075f, 0.007f);
        drawEllipse(0.62f, -0.735f, 0.12f, 0.008f);
    }
}

void drawCar()
{
    glPushMatrix();
    glTranslatef(carPosition, 0.0f, 0.0f);

    glScalef(-1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);

    glColor3ub(8, 35, 90);
    glVertex2f(-0.30f, -0.70f);
    glVertex2f(-0.05f, -0.70f);

    glColor3ub(35, 110, 190);
    glVertex2f(-0.05f, -0.58f);
    glVertex2f(-0.30f, -0.58f);

    glEnd();

    glBegin(GL_QUADS);

    glColor3ub(30, 100, 175);
    glVertex2f(-0.25f, -0.58f);
    glVertex2f(-0.10f, -0.58f);

    glColor3ub(100, 175, 225);
    glVertex2f(-0.14f, -0.49f);
    glVertex2f(-0.21f, -0.49f);

    glEnd();

    glColor3ub(15, 45, 75);
    glBegin(GL_POLYGON);

    glVertex2f(-0.225f, -0.57f);
    glVertex2f(-0.115f, -0.57f);
    glVertex2f(-0.15f, -0.50f);
    glVertex2f(-0.185f, -0.50f);

    glEnd();

    glColor3ub(140, 210, 240);
    glLineWidth(2.0f);
    glBegin(GL_LINES);

    glVertex2f(-0.19f, -0.52f);
    glVertex2f(-0.17f, -0.52f);

    glEnd();

    glColor3ub(190, 195, 205);
    drawQuad(-0.32f, -0.69f, -0.30f, -0.65f);
    drawQuad(-0.05f, -0.69f, -0.025f, -0.65f);

    glColor3ub(255, 245, 170);
    drawQuad(-0.065f, -0.64f, -0.05f, -0.60f);

    glColor3ub(220, 20, 20);
    drawQuad(-0.30f, -0.64f, -0.285f, -0.60f);

    glColor3ub(20, 20, 20);
    drawCircle(-0.25f, -0.70f, 0.038f);
    drawCircle(-0.10f, -0.70f, 0.038f);

    glColor3ub(195, 205, 215);
    drawCircle(-0.25f, -0.70f, 0.020f);
    drawCircle(-0.10f, -0.70f, 0.020f);

    glColor3ub(65, 75, 90);
    drawCircle(-0.25f, -0.70f, 0.008f);
    drawCircle(-0.10f, -0.70f, 0.008f);

    glPopMatrix();
}

void drawGrass()
{
    if (monsoonMode)
        glColor3ub(31, 91, 54);
    else if (winterMode)
        glColor3ub(202, 222, 233);
    else if (springMode)
        glColor3ub(45, 125, 45);
    else if (fallMode)
        glColor3ub(142, 94, 42);
    else
        glColor3ub(43, 119, 38);
    glLineWidth(2.0f);
    glBegin(GL_LINES);

    for (float x = -viewWidth; x < viewWidth; x += 0.15f)
    {
        glVertex2f(x, -0.61f);
        glVertex2f(x - 0.025f, -0.57f);
        glVertex2f(x, -0.61f);
        glVertex2f(x + 0.025f, -0.58f);
    }

    glEnd();
}

void drawFlower(float x, float y)
{
    if (monsoonMode)
        glColor3ub(184, 205, 194);
    else if (winterMode)
        glColor3ub(218, 235, 244);
    else if (springMode)
        glColor3ub(245, 105, 155);
    else if (fallMode)
        glColor3ub(222, 147, 55);
    else
        glColor3ub(250, 248, 225);
    drawCircle(x - 0.012f, y, 0.009f);
    drawCircle(x + 0.012f, y, 0.009f);
    drawCircle(x, y + 0.012f, 0.009f);
    drawCircle(x, y - 0.012f, 0.009f);

    if (monsoonMode)
        glColor3ub(120, 145, 127);
    else if (winterMode)
        glColor3ub(194, 163, 104);
    else if (springMode)
        glColor3ub(255, 220, 70);
    else if (fallMode)
        glColor3ub(151, 66, 35);
    else
        glColor3ub(255, 205, 55);
    drawCircle(x, y, 0.007f);
}

void drawSummerFlowers()
{
    drawFlower(-1.32f, -0.595f);
    drawFlower(-0.98f, -0.585f);
    drawFlower(0.72f, -0.592f);
    drawFlower(1.34f, -0.588f);
}

void drawSpringFlower(float x, float y, float s,
                      int petalR, int petalG, int petalB)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(s, s, 1.0f);

    glColor3ub(35, 115, 45);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, -0.02f);
    glVertex2f(0.0f, 0.12f);
    glEnd();

    glColor3ub(55, 145, 55);
    drawEllipse(-0.035f, 0.045f, 0.035f, 0.015f);
    drawEllipse(0.035f, 0.075f, 0.035f, 0.015f);

    glColor3ub(petalR, petalG, petalB);
    for (int j = 0; j < 6; j++)
    {
        float angle = 2.0f * pi * j / 6.0f;
        drawCircle(0.032f * cos(angle),
                   0.16f + 0.032f * sin(angle), 0.025f);
    }

    glColor3ub(255, 215, 55);
    drawCircle(0.0f, 0.16f, 0.018f);
    glPopMatrix();
}

void drawSpringFlowerField()
{
    drawSpringFlower(-1.37f, -0.63f, 0.72f, 245, 90, 145);
    drawSpringFlower(-1.05f, -0.62f, 0.80f, 255, 205, 55);
    drawSpringFlower(-0.70f, -0.64f, 0.70f, 160, 95, 220);
    drawSpringFlower(-0.34f, -0.63f, 0.76f, 245, 100, 115);
    drawSpringFlower(0.40f, -0.63f, 0.70f, 255, 205, 55);
    drawSpringFlower(0.76f, -0.63f, 0.75f, 160, 100, 220);
    drawSpringFlower(1.12f, -0.64f, 0.68f, 245, 95, 145);
    drawSpringFlower(1.38f, -0.62f, 0.72f, 255, 125, 65);
}

// FALL LEAVES
void drawLeaf(float x, float y, float s, float angle, int colorIndex)
{
    glPushMatrix();

    glTranslatef(x, y, 0.0f);
    glRotatef(angle, 0.0f, 0.0f, 1.0f);
    glScalef(s, s, 1.0f);

    if (colorIndex == 0)
        glColor3ub(226, 91, 35);
    else if (colorIndex == 1)
        glColor3ub(246, 169, 45);
    else if (colorIndex == 2)
        glColor3ub(174, 58, 35);
    else
        glColor3ub(204, 124, 39);

    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 0.075f);
    glVertex2f(0.045f, 0.025f);
    glVertex2f(0.035f, -0.035f);
    glVertex2f(0.0f, -0.065f);
    glVertex2f(-0.035f, -0.035f);
    glVertex2f(-0.045f, 0.025f);
    glEnd();

    glColor3ub(112, 65, 34);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, -0.055f);
    glVertex2f(0.0f, 0.055f);
    glEnd();

    glPopMatrix();
}

void initializeLeaves()
{
    for (int i = 0; i < leafCount; i++)
    {
        leafX[i] = -viewWidth + 2.0f * viewWidth *
                   fmod(i * 0.618f, 1.0f);

        leafY[i] = -0.05f + 1.15f *
                   fmod(i * 0.371f, 1.0f);

        leafSpeed[i] = 0.003f +
                       0.006f * fmod(i * 0.527f, 1.0f);

        leafDrift[i] = -0.003f +
                       0.006f * fmod(i * 0.437f, 1.0f);

        leafAngle[i] = fmod(i * 47.0f, 360.0f);

        leafTurn[i] = -2.5f +
                      5.0f * fmod(i * 0.319f, 1.0f);

        leafColor[i] = i % 4;
        leafRespawnCount[i] = 0;
    }
}

void drawFallingLeaves()
{
    for (int i = 0; i < leafCount; i++)
    {
        drawLeaf(leafX[i], leafY[i],
                 0.55f, leafAngle[i], leafColor[i]);
    }
}

void updateLeaves(int value)
{
    if (fallMode)
    {
        for (int i = 0; i < leafCount; i++)
        {
            leafY[i] -= leafSpeed[i];

            leafX[i] += leafDrift[i] +
                        0.0015f * sin(leafAngle[i] * pi / 180.0f);

            leafAngle[i] += leafTurn[i];

            if (leafY[i] < -1.05f)
            {
                leafRespawnCount[i]++;

                leafY[i] = 1.05f +
                    0.50f * fmod((i + 1) * 0.371f +
                    leafRespawnCount[i] * 0.173f, 1.0f);

                leafX[i] = -viewWidth +
                    2.0f * viewWidth *
                    fmod((i + 1) * 0.618f +
                    leafRespawnCount[i] * 0.293f, 1.0f);

                leafSpeed[i] = 0.003f +
                    0.006f * fmod((i + 1) * 0.527f +
                    leafRespawnCount[i] * 0.137f, 1.0f);

                leafColor[i] = (i + leafRespawnCount[i]) % 4;
            }

            if (leafX[i] < -viewWidth - 0.1f)
                leafX[i] = viewWidth + 0.1f;
            else if (leafX[i] > viewWidth + 0.1f)
                leafX[i] = -viewWidth - 0.1f;
        }

        glutPostRedisplay();
    }

    glutTimerFunc(30, updateLeaves, 0);
}

// MONSOON RAIN

void initializeRain()
{
    for (int i = 0; i < RAIN_COUNT; i++)
    {
        rainX[i] = -1.0f + 2.0f * fmod(i * 0.618f, 1.0f);
        rainY[i] = -1.0f + 2.0f * fmod(i * 0.371f, 1.0f);
        rainSpeed[i] = 0.020f + fmod(i * 0.009f, 0.025f);
    }
}

void updateRain(int value)
{
    if (monsoonMode)
    {
        for (int i = 0; i < RAIN_COUNT; i++)
        {
            rainY[i] -= rainSpeed[i];
            rainX[i] -= 0.0018f;

            if (rainY[i] < -1.05f)
            {
                rainY[i] = 1.05f;
                rainX[i] = -1.0f + 2.0f * fmod(i * 0.619f, 1.0f);
            }

            if (rainX[i] < -1.05f)
                rainX[i] = 1.05f;
        }

        glutPostRedisplay();
    }

    glutTimerFunc(25, updateRain, 0);
}

void drawRain()
{
    if (!monsoonMode)
        return;

    glColor3ub(178, 211, 224);
    glLineWidth(1.2f);
    glBegin(GL_LINES);

    for (int i = 0; i < RAIN_COUNT; i++)
    {
        float x = rainX[i] * viewWidth;
        glVertex2f(x, rainY[i]);
        glVertex2f(x - 0.016f, rainY[i] - 0.050f);
    }

    glEnd();
}

// WINTER SNOW
void initializeSnow()
{
    for (int i = 0; i < SNOW_COUNT; i++)
    {
        snowX[i] = -1.0f + 2.0f * fmod(i * 0.618f, 1.0f);
        snowY[i] = -1.0f + 2.0f * fmod(i * 0.371f, 1.0f);
        snowSpeed[i] = 0.006f + fmod(i * 0.0017f, 0.009f);
        snowSize[i] = 0.003f + fmod(i * 0.0007f, 0.003f);
    }
}

void updateSnow(int value)
{
    if (winterMode)
    {
        for (int i = 0; i < SNOW_COUNT; i++)
        {
            snowY[i] -= snowSpeed[i];
            snowX[i] -= 0.0012f;

            if (snowY[i] < -1.05f)
            {
                snowY[i] = 1.05f;
                snowX[i] = -1.0f + 2.0f * fmod(i * 0.619f, 1.0f);
            }

            if (snowX[i] < -1.05f)
                snowX[i] = 1.05f;
        }

        glutPostRedisplay();
    }

    glutTimerFunc(30, updateSnow, 0);
}

void drawSnowfall()
{
    if (!winterMode)
        return;

    glColor3ub(255, 255, 255);
    for (int i = 0; i < SNOW_COUNT; i++)
    {
        float x = snowX[i] * viewWidth;
        drawCircle(x, snowY[i], snowSize[i]);
    }
}

// LIGHT EFFECT (darkens the scene at night)
void lightOn()
{
    GLfloat global_ambient[] = {
        1.0f - 0.65f * nightFactor,
        1.0f - 0.55f * nightFactor,
        1.0f - 0.30f * nightFactor,
        1.0f
    };

    glEnable(GL_LIGHTING);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
}

void lightOff()
{
    glDisable(GL_COLOR_MATERIAL);
    glDisable(GL_LIGHTING);
}

// DISPLAY
void displayDay()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    glScalef(1.0f / viewWidth, 1.0f, 1.0f);

    drawSky();

    drawSun();

    lightOn();

    drawHills();

    drawDistantBirds();

    drawLand();

    drawRiver();

    drawBridge();

    drawBoat();

    drawClouds();

    drawTree(-1.15f, -0.43f, 0.75f);
    drawTree(0.10f, -0.43f, 0.80f);
    drawTree(1.20f, -0.43f, 0.70f);

    drawHouse(-0.78f, -0.43f, 0.75f, 125, 65, 35);

    drawHouse(0.68f, -0.43f, 1.05f, 145, 48, 35);

    drawGrass();
    drawSummerFlowers();
    if (springMode)
        drawSpringFlowerField();

    drawRoad();

    drawFlyingBird();

    drawCar();

    drawFlyingButterflies();

    if (fallMode && !monsoonMode)
        drawFallingLeaves();

    drawRain();
    drawSnowfall();

    lightOff();
    glutSwapBuffers();
}

void displayNight()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    glScalef(1.0f / viewWidth, 1.0f, 1.0f);

    drawSky();

    drawSun();

    drawMoon();

    lightOn();

    drawHills();

    drawDistantBirds();

    drawLand();

    drawRiver();

    drawBridge();

    drawBoat();

    drawClouds();

    drawTree(-1.15f, -0.43f, 0.75f);
    drawTree(0.10f, -0.43f, 0.80f);
    drawTree(1.20f, -0.43f, 0.70f);

    drawHouse(-0.78f, -0.43f, 0.75f, 125, 65, 35);

    drawHouse(0.68f, -0.43f, 1.05f, 145, 48, 35);

    drawGrass();
    drawSummerFlowers();
    if (springMode)
        drawSpringFlowerField();

    drawRoad();

    drawFlyingBird();

    drawCar();

    drawFlyingButterflies();

    if (fallMode && !monsoonMode)
        drawFallingLeaves();

    drawRain();
    drawSnowfall();

    lightOff();
    glutSwapBuffers();
}

void display()
{
    if (sunY < 0.72f)
        displayNight();
    else
        displayDay();
}

void reshape(int width, int height)
{
    if (height == 0)
        height = 1;

    glViewport(0, 0, width, height);

    float aspect = (float)width / (float)height;
    viewWidth = aspect;
}

// MAIN FUNCTION
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1200, 800);
    glutInitWindowPosition(50, 30);
    glutCreateWindow("Village Scenery - Summer, Fall, Monsoon, Winter and Spring");

    glShadeModel(GL_SMOOTH);

    glClearColor(0.5f, 0.8f, 1.0f, 1.0f);

    glutDisplayFunc(display);
    glutSpecialFunc(SpecialInput);
    glutMouseFunc(handleMouse);
    glutKeyboardFunc(handleKeypress);
    glutReshapeFunc(reshape);

    updateSound();

    glutTimerFunc(30, updateBird, 0);
    glutTimerFunc(30, updateCar, 0);
    glutTimerFunc(40, updateCloud, 0);
    glutTimerFunc(30, updateBoat, 0);
    glutTimerFunc(30, updateSun, 0);
    glutTimerFunc(30, updateLeaves, 0);

    initializeRain();
    glutTimerFunc(25, updateRain, 0);

    initializeSnow();
    glutTimerFunc(30, updateSnow, 0);

    glutTimerFunc(30, updateButterfly, 0);

    glutMainLoop();

    return 0;
}
