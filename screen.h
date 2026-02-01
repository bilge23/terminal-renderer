#ifndef SCREEN_H
#define SCREEN_H

#define HEIGHT 50
#define WIDTH  120

extern int screen[HEIGHT][WIDTH];

void setpixel(int x, int y);
void clearscreen();
void printscreen();
void drawHorizontalline(int x, int y, int x2, int thickness);
void drawWall(int columnX, double distance, double rayAngle, double playerAngle);
void removeHorizontalline(int x, int y, int x2, int thickness);
void renderFrame(int fps); // takes FPS now

#endif
