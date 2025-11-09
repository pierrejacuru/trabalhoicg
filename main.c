/* Trabalho 3 – Bola 2D Rebatendo + Luz Piscante
   Estilo Professor – #include <glut.h> – Dev-C++ (C89)
   Autor: [Seu Nome]
*/

#include <glut.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>        // para exit()

/* ---------- Configurações ---------- */
#define W 600
#define H 400

/* ---------- Estado da bola ---------- */
float x = W/2.0f, y = H/2.0f;
float vx = 4.0f, vy = 3.0f;
float r = 30.0f;

/* ---------- Estados da luz ---------- */
int estado = 1;           // 0 = OFF, 1 = ON (fixa), 2 = BLINK
bool visivel = true;
int contador = 0;

/* ---------- Variáveis globais para loops (C89) ---------- */
int i;                    // usado nos for
const char* c;            // usado no loop de texto

/* ---------- Desenha a bola + brilho ---------- */
void desenhaBola() {
    float cor[4] = {0.27f, 0.51f, 1.0f, 1.0f};  // azul padrão

    /* Aplica lógica de estado */
    if (estado == 0) {
        cor[0] = cor[1] = cor[2] = 0.2f;       // cinza escuro (apagada)
    } else if (estado == 2) {
        contador++;
        if (contador > 15) {
            contador = 0;
            visivel = !visivel;
        }
        if (!visivel) cor[3] = 0.0f;           // invisível
    }

    /* Desenha bola principal */
    glColor4fv(cor);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (i = 0; i <= 40; i++) {
        float a = i * 6.283185f / 40.0f;       // 2p / 40
        glVertex2f(x + r * cosf(a), y + r * sinf(a));
    }
    glEnd();

    /* Brilho extra (só quando ligada e visível) */
    if (estado == 1 && visivel) {
        glColor4f(1.0f, 1.0f, 0.4f, 0.2f);     // amarelo translúcido
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for (i = 0; i <= 40; i++) {
            float a = i * 6.283185f / 40.0f;
            glVertex2f(x + r*2.0f * cosf(a), y + r*2.0f * sinf(a));
        }
        glEnd();
    }
}

/* ---------- Função de desenho (display) ---------- */
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    /* Movimento + rebote nas bordas */
    x += vx;
    y += vy;

    if (x - r < 0.0f || x + r > W) {
        vx = -vx;
        x = (x - r < 0.0f) ? r : W - r;
    }
    if (y - r < 0.0f || y + r > H) {
        vy = -vy;
        y = (y - r < 0.0f) ? r : H - r;
    }

    desenhaBola();

    /* Texto de estado */
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(10.0f, H - 20.0f);
    const char* msg = (estado == 0) ? "DESLIGADA" :
                      (estado == 2) ? "PISCANDO" : "LIGADA";

    for (c = msg; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, *c);
    }

    glutSwapBuffers();
}

/* ---------- Timer (animação 60 FPS) ---------- */
void timer(int v) {
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);   // ~16ms = 60 FPS
}

/* ---------- Teclado (espaço = muda estado, ESC = sai) ---------- */
void teclado(unsigned char key, int a, int b) {
    if (key == 27) exit(0);        // ESC
    if (key == ' ') {
        estado = (estado + 1) % 3; // 0 ? 1 ? 2 ? 0
    }
}

/* ---------- Mouse (clique na bola = alterna piscar) ---------- */
void mouse(int botao, int estadoBotao, int mx, int my) {
    if (botao == GLUT_LEFT_BUTTON && estadoBotao == GLUT_DOWN) {
        float dx = mx - x;
        float dy = (H - my) - y;   // y do GLUT é invertido
        if (dx*dx + dy*dy <= r*r) {
            estado = (estado == 2) ? 1 : 2;  // alterna entre ON e BLINK
        }
    }
}

/* ---------- Função principal ---------- */
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(W, H);
    glutCreateWindow("Trabalho 3 - Bola com Luz");

    glClearColor(0.08f, 0.08f, 0.08f, 1.0f);   // fundo escuro

    /* Projeção 2D (pixel-perfect) */
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, W, 0.0, H);
    glMatrixMode(GL_MODELVIEW);

    /* Callbacks */
    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);
    glutKeyboardFunc(teclado);
    glutMouseFunc(mouse);

    glutMainLoop();
    return 0;
}
