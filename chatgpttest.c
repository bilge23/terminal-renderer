#include "screen.h"
#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define MAP_SIZE 8
#define MOVE_SPEED 0.05
#define ROT_SPEED 0.03

int map[MAP_SIZE][MAP_SIZE] = {
    {1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,1},
    {1,0,0,0,1,0,0,1},
    {1,0,0,0,0,0,0,1},
    {1,0,1,0,0,0,0,1},
    {1,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1},
};

// Non-blocking input setup
void setNonBlocking(int enable) {
    struct termios ttystate;
    tcgetattr(STDIN_FILENO, &ttystate);
    if (enable) {
        ttystate.c_lflag &= ~(ICANON | ECHO); // turn off canonical mode and echo
        ttystate.c_cc[VMIN] = 0;
        ttystate.c_cc[VTIME] = 0;
    } else {
        ttystate.c_lflag |= ICANON | ECHO;
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &ttystate);
}

int kbhit() {
    struct timeval tv = {0L, 0L};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(0, &fds);
    return select(1, &fds, NULL, NULL, &tv);
}

int main() {
    setlocale(LC_ALL, "");
    setNonBlocking(1);

    double playerX = 4.0, playerY = 6.0;
    double playerAngle = 0;
    double fov = M_PI / 3;
    int numRays = WIDTH;
    double maxDistance = 8.0;

    while(1) {
        removeHorizontalline(WIDTH / 2 - 15, 0, WIDTH / 4, 1);
        removeHorizontalline(WIDTH / 2 - 15, 4, WIDTH / 4, 1); 

        // Input handling
        if (kbhit()) {
            char key = getchar();
            if (key == 'a' || key == 'A') playerAngle -= ROT_SPEED;
            if (key == 'd' || key == 'D') playerAngle += ROT_SPEED;

            if (key == 'w' || key == 'W') {
                double nx = playerX + cos(playerAngle) * MOVE_SPEED;
                double ny = playerY + sin(playerAngle) * MOVE_SPEED;
                if (map[(int)ny][(int)nx] == 0) {
                    playerX = nx;
                    playerY = ny;
                }
            }

            if (key == 's' || key == 'S') {
                double nx = playerX - cos(playerAngle) * MOVE_SPEED;
                double ny = playerY - sin(playerAngle) * MOVE_SPEED;
                if (map[(int)ny][(int)nx] == 0) {
                    playerX = nx;
                    playerY = ny;
                }
            }
        }

        // Raycasting
        for(int col = 0; col < numRays; col++) {
            double rayAngle = playerAngle - fov/2 + (fov * col) / numRays;

            double rayDist = 0;
            int hit = 0;

            while(rayDist < maxDistance && !hit) {
                rayDist += 0.05;

                double testX = playerX + cos(rayAngle) * rayDist;
                double testY = playerY + sin(rayAngle) * rayDist;

                int mapX = (int)testX;
                int mapY = (int)testY;

                if(mapX < 0 || mapX >= MAP_SIZE || mapY < 0 || mapY >= MAP_SIZE || map[mapY][mapX] == 1) {
                    hit = 1;
                }
            }

            double corrected = rayDist * cos(rayAngle - playerAngle);
            int wallHeight = (int)(HEIGHT / (corrected + 0.0001));
            if(wallHeight > HEIGHT) wallHeight = HEIGHT;
            if(wallHeight < 1) wallHeight = 1;

            int wallTop = (HEIGHT / 2) - (wallHeight / 2);
            int wallBottom = wallTop + wallHeight;
            if(wallTop < 0) wallTop = 0;
            if(wallBottom >= HEIGHT) wallBottom = HEIGHT - 1;

            for(int y = wallTop; y <= wallBottom; y++) {
                setpixel(col, y);
            }
        }
        
        renderFrame(30);

    }

    setNonBlocking(0);
    return 0;
}
