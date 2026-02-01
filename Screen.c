#include "screen.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <unistd.h>

int screen[HEIGHT][WIDTH];

void setpixel(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    screen[y][x] = 1;
}
void sremovepixel(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    screen[y][x] = 0;
}
void removeHorizontalline(int x, int y, int x2, int thickness){
    if (y >= HEIGHT) return;
    if( x <0 ) x = 0;
    if( x2 >= WIDTH ) x2 = WIDTH - 1;
    if( y + thickness > HEIGHT ) thickness = HEIGHT - y;
    
    for(int i = x; i <= x2; i++){
        for(int j = 0; j < thickness; j++){
            sremovepixel(i, y + j);
        }
    }
}

void clearscreen() {
    memset(screen, 0, sizeof(screen));
}

void printscreen() {
    printf("\033[2J\033[H");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf(screen[y][x] ? "█" : " ");
        }
        putchar('\n');
    }
    fflush(stdout);
}

void drawHorizontalline(int x, int y, int x2, int thickness){
    if (y >= HEIGHT) return;
    if( x <0 ) x = 0;
    if( x2 >= WIDTH ) x2 = WIDTH - 1;
    if( y + thickness > HEIGHT ) thickness = HEIGHT - y;
    
    for(int i = x; i <= x2; i++){
        for(int j = 0; j < thickness; j++){
            setpixel(i, y + j);
        }
    }
}


void drawWall(int columnX, double distance, double rayAngle, double playerAngle) {
    double correctedDistance = distance * cos(rayAngle - playerAngle);

    double scale = 0.5f;  
    int wallHeight = (int)(HEIGHT / (correctedDistance * scale + 0.0001));

    if (wallHeight > HEIGHT) wallHeight = HEIGHT;
    if (wallHeight < 1) wallHeight = 1;

    int wallTop = (HEIGHT / 2) - (wallHeight / 2);
    int wallBottom = wallTop + wallHeight;

    if (wallTop < 0) wallTop = 0;
    if (wallBottom >= HEIGHT) wallBottom = HEIGHT - 1;

    for (int y = wallTop; y <= wallBottom; y++) {
        setpixel(columnX, y);
    }
}


void renderFrame(int fps) {
    printscreen();
    clearscreen();
    if(fps <= 0) fps = 30; 
    usleep(1000000 / fps);
}
