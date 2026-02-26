#include <iostream>
#include <raylib.h>
#include <deque>
#include <raymath.h>

using namespace std;

Color green={173,204,93,255};
Color DarkGreen={43,51,24,255};

int cellSize=30;
int cellCount=25; 
int offset=70;

double lastUpdateTime=0;

bool ElementInDeque(Vector2 element,deque<Vector2>deque)
{
    for(unsigned int i=0;i<deque.size();i++)
    {
        if(Vector2Equals(deque[i],element))
        return true;
    }
    return false;

}


bool eventTiggered(double interval)
{
    double currentTime=GetTime();
    if(currentTime-lastUpdateTime>=interval)
    {
        lastUpdateTime=currentTime;
        return true;
    }
    return false;

}

class Snake
{
   public:
    deque<Vector2>body={Vector2{6,9},Vector2{5,9},Vector2{4,9}};
    Vector2 direction={1,0};
    bool addSegment=false;

    void Draw()
    {
        for(unsigned int i=0;i<body.size();i++)
        {
            int x=body[i].x;
            int y=body[i].y;
            Rectangle segment=Rectangle{offset+x*cellSize,offset+y*cellSize,(float)cellSize,(float)cellSize};
            DrawRectangleRounded(segment,0.5,6,DarkGreen);
        }
    }
     void Update()
    {
        body.push_front(Vector2Add(body[0],direction));
      if(addSegment==true)
      {
        //inc the size
        addSegment=false;
      }
      else 
      {
          body.pop_back();
      }

    }

    void reset()
    {
        body={Vector2{6,9},Vector2{5,9},Vector2{4,9}};
        direction={1,0};
        
    }

   
};

class Food{
    public:


    Vector2 position;
    Texture2D texture;
    
    Food(deque<Vector2>SnakeBody)     // load foood when ever the obj created
    {
        Image image=LoadImage("Graphics/food.png");
        texture=LoadTextureFromImage(image);
        UnloadImage(image);
        position = GenerateRandomPos(SnakeBody);
    }
    ~Food()
    {
        UnloadTexture(texture);
    }

    void Draw()
    {
        // DrawRectangle(position.x*cellSize,position.y * cellCount,cellSize,cellSize,DarkGreen);
        DrawTexture(texture,offset +position.x * cellSize,offset+ position.y * cellSize,WHITE);
    }

    Vector2 GenerateRandomCell()
    {
       float x=GetRandomValue(0,cellCount-1);
       float y=GetRandomValue(0,cellCount-1);
       return {x,y};
    }

   


    Vector2 GenerateRandomPos(deque<Vector2>SnakeBody)
    {
      

       Vector2 position=GenerateRandomCell();
       while(ElementInDeque(position,SnakeBody))
       {
          position=GenerateRandomCell();
       }
       return position;
    }
    
};

class Game{
    public:
       Food food=Food(snake.body);
     Snake snake=Snake();
     int score=0;
     int highScore=0;
     bool running=true;

     void GameOver()
     {
        cout<<"game over"<<endl;
        snake.reset();
        food.position=food.GenerateRandomPos(snake.body);
        running=false;
        if(highScore<score)
        {
            highScore=score;
        }
        score=0;
     }

     void draw()
     {
        food.Draw();
        snake.Draw();
     }

     void update()
     {
        if(running)
        {
        snake.Update();
        CheckCollisionWithFood();
        CheckCollisionWithEdges();
        checkCollisionWithTail();
        }
     }

     void CheckCollisionWithFood()
     {
        if(Vector2Equals(snake.body[0],food.position))
        {
            cout<<"eating food"<<endl;
            food.position=food.GenerateRandomPos(snake.body);
            snake.addSegment=true;
            score+=5;
            if(highScore<score)
        {
            highScore=score;
        }
        }
     }

     void CheckCollisionWithEdges()
     {
        if(snake.body[0].x==cellCount || snake.body[0].x==-1)
        {
            GameOver();
            cout<<"out of boundry"<<endl;
        }
        if(snake.body[0].y==cellCount || snake.body[0].y==-1)
        {
            GameOver();
             cout<<"out of boundry"<<endl;
         }
     }
     
      void checkCollisionWithTail()
    {
        deque<Vector2>HeadlessBody=snake.body;
        HeadlessBody.pop_front();
        if(ElementInDeque(snake.body[0],HeadlessBody))
        {
            GameOver();
        }
    }
};


int main () {

    cout<<"starting the game..."<<endl;
    InitWindow(2*offset + cellCount* cellSize,2* offset + cellCount*cellSize,"ByteSnake");
     SetTargetFPS(60);
     
     Game game=Game();

    while(WindowShouldClose()==false) //esc buttton
    {
        BeginDrawing();
       //drawing 
     if(eventTiggered(0.2))
     {
         game.update();

     }


     if(IsKeyPressed(KEY_UP) && game.snake.direction.y!=1)
     {
        game.snake.direction={0,-1};
        game.running=true;
     }
     if(IsKeyPressed(KEY_DOWN) && game.snake.direction.y!=-1)
     {
        game.snake.direction={0,1};
        game.running=true;
     }
     if(IsKeyPressed(KEY_LEFT) && game.snake.direction.x!=1)
     {
        game.snake.direction={-1,0};
        game.running=true;
     }
     if(IsKeyPressed(KEY_RIGHT) && game.snake.direction.x!=-1)
     {
        game.snake.direction={1,0};
        game.running=true;
     }

       ClearBackground(green);
       DrawRectangleLinesEx(Rectangle{(float)offset-5,(float)offset-5,(float)cellSize*cellCount+10,(float)cellCount*cellSize+10},5,DarkGreen);
       DrawText("ByteSnake",offset-5,20,40,DarkGreen);
       
       DrawText(TextFormat(" score : %i",game.score),offset-5,offset+cellSize*cellCount+10,40,DarkGreen);
       DrawText(TextFormat("high score : %i",game.highScore),offset+250,offset+cellSize*cellCount+10,40,DarkGreen);
       game.draw();

        EndDrawing();
    }


    CloseWindow();
    return 0;
}