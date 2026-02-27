#include <iostream>
#include <raylib.h>

using namespace std;

int player_score = 0; 
int cpu_score = 0;
bool started = false;

class Ball{
    public: 
    float x, y; 
    int speed_x, speed_y;   
    int radius; 

    void draw(){
         DrawCircle(x, y, radius, WHITE);
         
        

    }
    void update(){
        x+= speed_x;
        y+= speed_y;  
        if(y + radius >= GetScreenHeight() || y-radius <= 0  ){
            speed_y *= -1;
        }   
        if(x + radius >= GetScreenWidth()){ 
            player_score++;
            resetBall();
        } 
        
            if(  x-radius <= 0  ){
            cpu_score++;
            resetBall(); 
        }

    }

    void resetBall(){ 
        started = false;
        x = GetScreenWidth()/2;
        y = GetScreenHeight()/2;
        int speedChoice[2] = {-1, 1}; 
        speed_x *= speedChoice[GetRandomValue(0,1)];
        speed_y *= speedChoice[GetRandomValue(0,1)];
    }
}; 

class Paddle{
    protected:
    void Limitmovement(){ 
        if(y<= 0 ){
            y = 0;
        }
        if(y + height >= GetScreenHeight()){
            y = GetScreenHeight() - height;
        }
    }
public: 
float x, y;   
float width, height;
int speed; 

void draw(){
    DrawRectangle(x, y, width, height, WHITE);
}

void update(){
    if(IsKeyDown(KEY_UP)){
        y -= speed;
    }
    if(IsKeyDown(KEY_DOWN)){
        y += speed;
    }
    Limitmovement();

} 
};  

class CpuPaddle : public Paddle{
public:

    void update( int ball_y){
        if(y + height/2 < ball_y){
            y += speed;
        }
        if(y + height/2 > ball_y){
            y -= speed;
        }
       Limitmovement(); 

    }
}; 

Ball ball; 

Paddle player;
CpuPaddle cpu; 

int main() 
{
    cout<< "Starting game..." << endl;
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "My Pong Game");
    SetTargetFPS(60);

    ball.radius = 10;
    ball.x = screenWidth/2;
    ball.y = screenHeight/2;
    ball.speed_x = 5;
    ball.speed_y = 5;

    player.width = 25;
    player.height = 120;
    player.x = 10;
    player.y = screenHeight/2 - player.height/2;
    player.speed = 5;

    cpu.width = 25;
    cpu.height = 120;
    cpu.x = screenWidth - 35;
    cpu.y = screenHeight/2 - cpu.height/2;
    cpu.speed = 9;

    

    while(WindowShouldClose() == false ){
        BeginDrawing();


        //updating 
        if( IsKeyDown(KEY_UP) || IsKeyDown(KEY_DOWN) ){     
            started = true;
        }
        if(started) ball.update();  
        player.update();
        cpu.update(ball.y);
        

        //checking for collision 

        if( CheckCollisionCircleRec( Vector2{ball.x, ball.y}, ball.radius, Rectangle{player.x, player.y, player.width, player.height} ) ){
            ball.speed_x *= -1;
        }
        if( CheckCollisionCircleRec( Vector2{ball.x, ball.y}, ball.radius, Rectangle{cpu.x, cpu.y, cpu.width, cpu.height} ) ){
            ball.speed_x *= -1;
        }   

        //drawing 
        ClearBackground(BLACK); 
        DrawLine(screenWidth/2, 0, screenWidth/2, screenHeight, WHITE);
        
        
        ball.draw();    
        player.draw();
        cpu.draw();
        DrawText(TextFormat("%i", player_score), screenWidth/4-20, 20, 40, WHITE);
        DrawText(TextFormat("%i", cpu_score), 3*screenWidth/4-20, 20, 40, WHITE);
        EndDrawing(); 
    }


    CloseWindow(); 
    return 0; 
}