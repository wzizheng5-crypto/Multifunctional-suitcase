#include <windows.h>
#include <GL/glut.h>

#define _WCHAR_T_DEFINED

// Red-green texture data
#define r {0xff, 0x00, 0x00}  // Red
#define g {0x00, 0xff, 0x00}  // Green

GLubyte textureData[4][3] = {r, g, g, r};
GLuint textureID;
float scale = 1.0f;


// Global variables
float handleExtension = 0.0f;  // Handle extension (range 0.0 ~ 1.0)
bool extending = false;
bool retracting = false;

float rotateX = 20.0f;
float rotateY = 30.0f;

void initTexture() {
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, textureData);
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.9f, 0.9f, 0.9f, 1.0f);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_NORMALIZE);

    initTexture();

    GLfloat light_pos[] = {0.0f, 5.0f, 5.0f, 0.0f};     // Directional light (vector defines direction)
    GLfloat light_amb[] = {0.2f, 0.2f, 0.2f, 1.0f};     // Ambient light
    GLfloat light_dif[] = {0.8f, 0.8f, 0.8f, 1.0f};     // Diffuse light
    GLfloat light_spec[] = {0.5f, 0.5f, 0.5f, 1.0f};    // Specular light

    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_amb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_dif);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_spec);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
}


// Draw textured cube (unit cube)
void drawTexturedBox() {
    glBindTexture(GL_TEXTURE_2D, textureID);
    glBegin(GL_QUADS);

    // Front
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5f, -0.5f,  0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( 0.5f, -0.5f,  0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( 0.5f,  0.5f,  0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.5f,  0.5f,  0.5f);

    // Back
    glTexCoord2f(0.0f, 0.0f); glVertex3f( 0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-0.5f,  0.5f, -0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f( 0.5f,  0.5f, -0.5f);

    // Top
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5f,  0.5f,  0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( 0.5f,  0.5f,  0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( 0.5f,  0.5f, -0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.5f,  0.5f, -0.5f);

    // Bottom
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( 0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( 0.5f, -0.5f,  0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.5f, -0.5f,  0.5f);

    // Left
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-0.5f, -0.5f,  0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-0.5f,  0.5f,  0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.5f,  0.5f, -0.5f);

    // Right
    glTexCoord2f(0.0f, 0.0f); glVertex3f( 0.5f, -0.5f,  0.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( 0.5f, -0.5f, -0.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( 0.5f,  0.5f, -0.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f( 0.5f,  0.5f,  0.5f);

    glEnd();
}

// Draw suitcase
void drawSuitcase() {
    float boxHeight = 1.5f;
    float yTopOfBox = boxHeight * 0.5f;

    // Main body
    glPushMatrix();
    glColor3f(1.0f, 1.0f, 1.0f);
    glTranslatef(0.0f, 0.0f, 0.0f);
    glScalef(1.0f, boxHeight, 0.4f);
    drawTexturedBox();
    glPopMatrix();



    // Block0: upper-left (zipper)
    glPushMatrix();
    glColor3f(0.2f, 0.2f, 0.2f);
    glTranslatef(-0.25f, 0.25f * boxHeight, 0.21f);
    glScalef(0.4f, 0.05f * boxHeight, 0.01f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Block1: upper-right (sticker)
    glPushMatrix();
    glColor3f(0.8f, 0.1f, 0.1f);
    glTranslatef(0.25f, 0.25f * boxHeight, 0.21f);
    glScalef(0.3f, 0.2f * boxHeight, 0.01f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Block2: lower-left (barcode)
    for (int i = 0; i < 6; ++i) {
        glPushMatrix();
        glColor3f(0.0f, 0.0f, 0.0f);
        glTranslatef(-0.4f + i * 0.05f, -0.25f * boxHeight, 0.21f);
        glScalef(0.02f, 0.3f * boxHeight, 0.01f);
        glutSolidCube(1.0f);
        glPopMatrix();
    }

    // Block3: lower-right (lock)
    glPushMatrix();
    glColor3f(0.4f, 0.4f, 0.4f);
    glTranslatef(0.25f, -0.25f * boxHeight, 0.21f);
    glScalef(0.1f, 0.1f * boxHeight, 0.1f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Handle pole
    float handleLength = 0.1f + 0.5f * handleExtension;
    float yCenter = yTopOfBox + handleLength / 2.0f;
    glPushMatrix();
    glColor3f(0.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, yCenter, 0.0f);
    glScalef(0.05f, handleLength, 0.05f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Handle bar
    float yHandleTop = yTopOfBox + handleLength;
    glPushMatrix();
    glColor3f(0.1f, 0.1f, 0.1f);
    glTranslatef(0.0f, yHandleTop + 0.025f, 0.0f);
    glScalef(0.4f, 0.05f, 0.05f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Wheels
    for (float x = -0.4f; x <= 0.4f; x += 0.8f) {
        for (float z = -0.15f; z <= 0.15f; z += 0.3f) {
            glPushMatrix();
            glColor3f(0.0f, 0.0f, 0.0f);
            glTranslatef(x, -0.75f, z);
            glutSolidSphere(0.05f, 20, 20);
            glPopMatrix();
        }
    }
}

// Draw flattened shadow
void drawShadow() {
    GLfloat shadowMat[16] = {
        1, 0, 0, 0,
        0, 0, 0, 0,  // Flatten Y axis
        0, 0, 1, 0,
        0, 0.001f, 0, 1  // Slight lift to prevent Z-fighting
    };

    glDisable(GL_LIGHTING);
    glColor4f(0.0f, 0.0f, 0.0f, 0.3f);  // Semi-transparent black

    glPushMatrix();
    glMultMatrixf(shadowMat);
    drawSuitcase();
    glPopMatrix();

    glEnable(GL_LIGHTING);
}

// Display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(2.0, 2.0, 3.0,
              0.0, 0.0, 0.0,
              0.0, 1.0, 0.0);
    glScalef(scale, scale, scale);  // 应用缩放
    glRotatef(rotateX, 1.0, 0.0, 0.0);
    glRotatef(rotateY, 0.0, 1.0, 0.0);

    drawSuitcase();
    glutSwapBuffers();

    drawShadow();   // Shadow
    drawSuitcase(); // Original model
}

// Animation (handle extend/retract)
void idle() {
    if (extending && handleExtension < 1.0f) {
        handleExtension += 0.01f;
        if (handleExtension > 1.0f) handleExtension = 1.0f;
        glutPostRedisplay();
    } else if (retracting && handleExtension > 0.0f) {
        handleExtension -= 0.01f;
        if (handleExtension < 0.0f) handleExtension = 0.0f;
        glutPostRedisplay();
    }
}

// Keyboard interaction
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'e': extending = true; retracting = false; break;
        case 'r': retracting = true; extending = false; break;
        case 'a': rotateY -= 5.0f; glutPostRedisplay(); break;
        case 'd': rotateY += 5.0f; glutPostRedisplay(); break;
        case 'w': rotateX -= 5.0f; glutPostRedisplay(); break;
        case 's': rotateX += 5.0f; glutPostRedisplay(); break;
        case '+': case '=':  // 放大
            scale += 0.1f;
            if (scale > 3.0f) scale = 3.0f;
            glutPostRedisplay();
            break;
        case '-': case '_':  // 缩小
            scale -= 0.1f;
            if (scale < 0.2f) scale = 0.2f;
            glutPostRedisplay();
            break;
    }
}


void reshape(int w, int h) {
    if (h == 0) h = 1;
    float aspect = (float)w / (float)h;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, aspect, 1.0f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("OpenGL Suitcase: Red-Green Texture");

    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
