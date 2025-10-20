#include <GL/glut.h>
#include <cstdlib>

#define WIDTH 800
#define HEIGHT 600

bool espelhado = false;

float x = 0.0f, y = 0.0f;
float angulo = 0.0f;
float escalaTam = 1.0f;
float xrot = 0.0f, yrot = 0.0f;
float centroX = (-32.0 - 32.0 + 8.0 + 48.0 + 8.0)/5;
float centroY = (-24.0 + 56.0 + 56.0 - 64.0 -24.0)/5;

enum Escolha{nada, translacao, rotacao, escala};
Escolha escolha = nada;

class Poligono {
public:
    float r, g, b;

Poligono() {
    r = 1.0;
    g = 0.41;
    b = 0.71;
}

void desenhar() {
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    //glVertex2f(260.0f, 80.0f);
    //glVertex2f(260.0f, 160.0f);
    //glVertex2f(300.0f, 160.0f);
    //glVertex2f(340.0f, 40.0f);
    //glVertex2f(300.0f, 80.0f);
    //ficar nop centro = x ou y - centrox ou centroy -> e refaz as medias
    glVertex2f(-32.0f, -24.0f);
    glVertex2f(-32.0f, 56.0f);
    glVertex2f(8.0f, 56.0f);
    glVertex2f(48.0f, -64.0f);
    glVertex2f(8.0f, -24.0f);
    glEnd();
    }
};

Poligono p;

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glPushMatrix();

    glTranslatef(x, y, 0.0f);
    glTranslatef(WIDTH/2, HEIGHT/2, 0.0f);
    glTranslatef(centroX, centroY, 0.0f);
    glRotatef(angulo, xrot, yrot, 1.0f);
    glTranslatef(-centroX, -centroY, 0.0f);

    glScalef(escalaTam, escalaTam, 1.0f);

    if (espelhado){
        glScalef(1.0f, -1.0f, 1.0f);
    }

    p.desenhar();

    glPopMatrix();

    glutSwapBuffers();
}

void tecladoLetras(unsigned char tecla, int x, int y) {
    switch(tecla){
        case 't':
        case 'T':
            escolha = translacao;
            break;
        case 'r':
        case 'R':
            escolha = rotacao;
            break;
        case 's':
        case 'S':
            escolha = escala;
            break;
        case 'm': 
        case 'M':
            espelhado = !espelhado;
            break;
        case 'i': 
        case 'I':
            x = y = 0.0f;
            angulo = 0.0f;
            escalaTam = 1.0f;
            escolha = nada;
            break;
    }
    glutPostRedisplay();
}

void tecladoSetas(int tecla, int xx, int yy){
    switch(escolha){
        case translacao:
            switch(tecla){
                    case GLUT_KEY_UP:
                        y += 2.0f;
                        break;
                    case GLUT_KEY_DOWN:
                        y -= 2.0f;
                        break;
                    case GLUT_KEY_LEFT:
                        x -= 2.0f;
                        break;
                    case GLUT_KEY_RIGHT:
                        x += 2.0f;
                        break; 
                }
            break;
        case rotacao:
            switch(tecla){
                case GLUT_KEY_LEFT:
                    angulo += 45.0f;
                    break;
                case GLUT_KEY_RIGHT:
                    angulo -= 45.0f;
                    break;
                }
            break;
        case escala:
            switch(tecla){
                case GLUT_KEY_UP:
                    escalaTam *= 1.1f;
                    break;
                case GLUT_KEY_DOWN:
                    escalaTam *= 0.9f;
                    break;    
            }
            break;
            }
    glutPostRedisplay();
        
}

void init() {
    //glClearColor(0.0, 0.0, 0.0, 1.0);
    glClearColor(0.545f, 0.270f, 0.074f, 1.0f);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluOrtho2D(0, WIDTH, 0, HEIGHT);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Polígono - Escolha t para mover ou r para rotacionar ou s para aumentar ou diminuir ou m para espelhar");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(tecladoLetras);
    glutSpecialFunc(tecladoSetas);

    glutMainLoop();
    return 0;
}