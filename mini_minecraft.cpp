#include <SDL2/SDL.h>
#include <GL/glew.h>
#include <GL/gl.h>
#include <cmath>
#include <iostream>

// Configurações básicas
const int WIDTH = 800;
const int HEIGHT = 600;
const int WORLD_SIZE = 16;

float cameraX = 8, cameraY = 5, cameraZ = 20;
float camYaw = 3.14f, camPitch = 0;

bool keys[1024] = {false};
float lastX = WIDTH/2, lastY = HEIGHT/2;
bool mouseGrabbed = false;

// Função para criar cubo
void drawCube(int x, int y, int z, float r, float g, float b) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glColor3f(r, g, b);
    glutSolidCube(1.0f);
    glPopMatrix();
}

// Mundo básico plano
void drawWorld() {
    for(int i=0; i<WORLD_SIZE; ++i)
      for(int j=0; j<WORLD_SIZE; ++j)
        drawCube(i, 0, j, 0.4f, 0.7f, 0.2f); // 'grama'
}

void handleCamera(float delta) {
    float speed = 5.0f * delta;
    float dx = sin(camYaw) * speed;
    float dz = cos(camYaw) * speed;
    if(keys[SDL_SCANCODE_W]){
        cameraX += dx;
        cameraZ -= dz;
    }
    if(keys[SDL_SCANCODE_S]){
        cameraX -= dx;
        cameraZ += dz;
    }
    if(keys[SDL_SCANCODE_A]){
        cameraX -= dz;
        cameraZ -= dx;
    }
    if(keys[SDL_SCANCODE_D]){
        cameraX += dz;
        cameraZ += dx;
    }
    if(keys[SDL_SCANCODE_SPACE]) cameraY += speed;
    if(keys[SDL_SCANCODE_LCTRL]) cameraY -= speed;
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* win = SDL_CreateWindow("Mini Minecraft 3D", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_OPENGL);
    SDL_GLContext glctx = SDL_GL_CreateContext(win);
    glewInit();
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(70.0, (double)WIDTH/HEIGHT, 0.1, 100);
    glMatrixMode(GL_MODELVIEW);
    SDL_SetRelativeMouseMode(SDL_TRUE);

    bool running = true;
    Uint32 lastTick = SDL_GetTicks();
    SDL_Event e;
    while (running) {
        Uint32 currTick = SDL_GetTicks();
        float delta = (currTick-lastTick)/1000.f;
        lastTick = currTick;

        while (SDL_PollEvent(&e)) {
            if(e.type == SDL_QUIT) running = false;
            if(e.type == SDL_KEYDOWN) keys[e.key.keysym.scancode]=true;
            if(e.type == SDL_KEYUP) keys[e.key.keysym.scancode]=false;
            if(e.type == SDL_MOUSEMOTION) {
                camYaw += e.motion.xrel * 0.002f;
                camPitch -= e.motion.yrel * 0.002f;
                if(camPitch > 1.5f) camPitch = 1.5f;
                if(camPitch < -1.5f) camPitch = -1.5f;
            }
        }
        handleCamera(delta);

        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
        glLoadIdentity();
        float cx = cameraX, cy = cameraY, cz = cameraZ;
        float lx = cx + sin(camYaw)*cos(camPitch);
        float ly = cy + sin(camPitch);
        float lz = cz - cos(camYaw)*cos(camPitch);
        gluLookAt(cx,cy,cz, lx,ly,lz, 0,1,0);
        drawWorld();
        SDL_GL_SwapWindow(win);
    }
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}

// Para compilar: g++ mini_minecraft.cpp -o mini_mc -lSDL2 -lGL -lGLEW -lGLU -lglut
