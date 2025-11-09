#include "iGraphics.h"
#include <windows.h>
#include <mmsystem.h>
#include<Windows.h>


int state=0;
int egg_x, egg_y, egg_z, dy;
int basket1_x, basket2_x, basket3_x, dx1, dx2, dx3;
int basket1_y, basket2_y, basket3_y, df;
int basket_y;
int jump;
int score = 0;
int start;
int go, go1, go2, go3;
int frame;
int paused = 0;
int lives;
int live = 5;
int last_basket;
char *pause_text = "Press P to Pause";
char *resume_text = "Press R to Resume";

// Function to initialize game variables
void init_game()
{
    dy = 10;
    basket1_y = 50;
    basket2_y = basket1_y + 200;
    basket3_y = basket2_y + 200;
    basket1_x = rand() % 551;
    basket2_x = rand() % 551;
    basket3_x = rand() % 551;
    egg_x = basket1_x;
    egg_y = basket1_y + 80;
    dx1 = rand() % 7, dx2 = rand() % 7 + 1, dx3 = rand() % 8;
    go1 = basket1_y;
    go2 = basket2_y;
    go3 = basket3_y;
    last_basket = 0;
    jump = 0;

    if (live == 0)
        live = 5;
    lives = live;
    frame = 0;
    df = 10;
}

// Function to check if the egg is caught on the basket
void check_catch()
{
    if (egg_x >= basket1_x - 20 && egg_x <= basket1_x + 20 && basket1_y <= egg_y && egg_y < basket2_y)
    {
        egg_y = basket1_y + 20;
        egg_x += dx1;
        go = basket1_y;
        last_basket = 1;

    }
    else if (egg_x >= basket2_x - 20 && egg_x <= basket2_x + 20 && basket2_y <= egg_y && egg_y < basket3_y)
    {
        egg_y = basket2_y + 20;
        egg_x += dx2;
        go = basket2_y;
        last_basket = 2;
    }
    else if (egg_x >= basket3_x - 30 && egg_x <= basket3_x + 30 && basket3_y < egg_y)
    {
        egg_y = basket3_y + 20;
        egg_x += dx3;
        go = basket3_y;
        frame = 1;
        last_basket = 3;
    }
}

// function to draw game objects
void iDraw()
{
    if(state==0)
    {
         iShowBMP(0, 0, "menu.bmp");
        iSetColor(0, 0, 0);
        iText(100, 400, "Press G to play", GLUT_BITMAP_TIMES_ROMAN_24);
    }
    else if(state==1){
    iClear();
    iShowBMP(0, 0, "background.bmp");
    iShowBMP2(egg_x, egg_y, "egg.bmp", 0xffffff);
    iShowBMP2(0, 560, "egg.bmp", 0xffffff);
    iShowBMP2(basket1_x, basket1_y, "basket.bmp", 0x000000);
    iShowBMP2(basket2_x, basket2_y, "basket.bmp", 0x000000);
    iShowBMP2(basket3_x, basket3_y, "basket.bmp", 0x000000);
    if (jump)
        iShowBMP2(egg_x, egg_y, "egg1.bmp", 0xffffff);
    if (lives == 0)
        iShowBMP2(300, 300, "over.bmp", 0x000000);
    iSetColor(255, 255, 255);
    iText(50, 10, paused ? resume_text : pause_text, GLUT_BITMAP_TIMES_ROMAN_24);
    char lives_str[10];
    sprintf(lives_str, "Lives: %d", lives);
    iSetColor(0, 0, 0);
    iText(60, 575, lives_str, GLUT_BITMAP_HELVETICA_18);
    char score_str[10];
    sprintf(score_str, "Score: %d", score);
    iText(510, 575, score_str, GLUT_BITMAP_HELVETICA_18);
    }
    else if(state==2){
        iShowBMP(50,200,"over.bmp");
        iSetColor(255,255,255);
        iText(300, 220, "Press H to replay", GLUT_BITMAP_TIMES_ROMAN_24);
    }

}

void iMouseMove(int mx, int my)
{
    // do nothing
}

void iMouse(int button, int state, int mx, int my)
{
    // do nothing
}

void iKeyboard(unsigned char key)
{
   if (key == 'g' || key == 'G')
    {
        state= 1;
    }
    if (key == ' ')
    {
        jump = 1;
    }
    else if (key == 'p' || key == 'P')
    {
        paused = 1;
    }
    else if (key == 'r' || key == 'R')
    {
        paused = 0;
    }
     else if (key == 'h' || key == 'H')
    {
        state=1;
        init_game();
        score=0;
    }
    else if (key == 'o' || key == 'O')
    {
        init_game();
    }
}

void iSpecialKeyboard(unsigned char key)
{
    // do nothing
}

void move_baskets()
{
    basket1_x += dx1;
    basket2_x += dx2;
    basket3_x += dx3;

    if (basket1_x < 0 || basket1_x > 550)
    {
        dx1 = -dx1;
        basket1_x += dx1;
    }
    if (basket2_x < 0 || basket2_x > 550)
    {
        dx2 = -dx2;
        basket2_x += dx2;
    }
    if (basket3_x < 0 || basket3_x > 550)
    {
        dx3 = -dx3;
        basket3_x += dx3;
    }
}

void life()
{
    if (lives > 0)
    {
        if (last_basket == 1)
        {
            egg_x = basket1_x;
        }
        else if (last_basket == 2)
        {
            egg_x = basket2_x;
        }
        else if (last_basket == 3)
        {
            egg_x = basket3_x;
        }
        egg_y = go + 20;
    }
}

void jump_egg()
{
    if (jump)
    {
        score++;
        egg_y += dy;
        PlaySound("boom.wav", NULL, SND_ASYNC);
        if ((egg_y - go) >= 250)
        {
            jump = 0;
        }
    }
    else
    {
        egg_y -= dy;
        check_catch();
        if (egg_y <= 0)
        {
            PlaySound("crack.wav", NULL, SND_ASYNC);
            lives--;
            if (!frame)
                live = lives;
            if (lives)
                life();
            else{
                if(!live)state=2;
                init_game();


            }
        }
    }
}

void frame_change()
{
    if (frame)
    {
        basket1_y -= df;
        basket2_y -= df;
        basket3_y -= df;
        dx1 = 0;
        dx2 = 0;
        dx3 = 0;
    }
}

void on_timer()
{
    if (!paused)
    {
        move_baskets();
        jump_egg();
        frame_change();
    }
}
int main()
{
    init_game();
    iSetTimer(20, on_timer);
    iInitialize(600, 600, "Egg goes boom BOOM");
    return 0;
}
