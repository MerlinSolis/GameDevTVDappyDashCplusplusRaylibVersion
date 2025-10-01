

#include "raylib.h"
#include <vector>


class Player{
    private:
        Vector2 position;
        float yVelocity = 0.0f;
        Image imageStrip;
        Color colTint;
        float frameSpeed;
        float frameIndex = 0.0f;
        const int maxFrames = 6;
        std::vector<Texture2D>animationList;
        bool onGround = false;
        

    public:
        Player(Vector2 position,Image imageStrip){
            this->position = position;
            this->imageStrip = imageStrip;
            this->colTint = WHITE;
            this->frameSpeed = 12.0f;

            float frameWidth = imageStrip.width / this->maxFrames;
            float frameHeight = 128.0f;
            
            for(int frameCount = 0; frameCount < maxFrames; frameCount++){
                this->animationList.push_back(LoadTextureFromImage(ImageFromImage(imageStrip,Rectangle{frameCount * frameWidth,0,frameWidth,frameHeight})));
            }
        }

        ~Player(){
            for(auto &texture : animationList){
                UnloadTexture(texture);
            }
            animationList.clear();
        }


        void Update(float deltaTime,float gravityRate){
            this->frameIndex += this->frameSpeed * deltaTime;
            if(this->frameIndex >= this->maxFrames){
                this->frameIndex = 0.0f;
            }
            // this->yVelocity += gravityRate * deltaTime;
            this->yVelocity += gravityRate * deltaTime;
            // this->position.y += this->yVelocity * deltaTime;
            this->position.y += this->yVelocity * deltaTime;

            float frameHeight = this->animationList[int(this->frameIndex)].height;
            if(this->position.y + frameHeight >= GetScreenHeight()){
                this->position.y = GetScreenHeight() - frameHeight;
                this->yVelocity = 0.0f;
                this->onGround = true;

                // if(IsKeyPressed(KEY_SPACE)){
                //     this->yVelocity = -800;
                // }else{
                //     this->yVelocity /= 4;
                // }

            }

            if(IsKeyPressed(KEY_SPACE) && this->onGround){
                this->yVelocity = -700;
                this->onGround = false;
            }else if(IsKeyReleased(KEY_SPACE)){
                if(yVelocity < 0){
                    this->yVelocity /= 2;
                }
                
            }

        }

        void Draw(){
            DrawTextureV(this->animationList[int(this->frameIndex)],this->position,this->colTint);
        }


};



int main(void){

    const int screen_width = 512;
    const int screen_height = 380;
    const char* app_title = "Dapper Dasher";
    const int fps_cap = 60;
    InitWindow(screen_width,screen_height,app_title);
    SetTargetFPS(fps_cap);
    Color bgColor = VIOLET;

    float gravityRate = screen_height*3;

    Image playerImageStrip = LoadImage("./textures/scarfy.png");
    Player player = Player(Vector2{screen_width * 0.1,0.0f},playerImageStrip);
    UnloadImage(playerImageStrip);

    while(!WindowShouldClose()){
        float deltaTime = GetFrameTime();

        player.Update(deltaTime,gravityRate);

        BeginDrawing();
        ClearBackground(bgColor);

        player.Draw();

        EndDrawing();
    }
    CloseWindow();
    

    return 0;
}