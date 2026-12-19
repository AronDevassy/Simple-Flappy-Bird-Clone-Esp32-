#include<Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>

Adafruit_SSD1306 display(128,64,&Wire,-1);

const int8_t Gravity = 2;
const int8_t flapPower = 4; 

struct Bird{
  int8_t x;
  int8_t y;
  int8_t w;
  int8_t h;
};

struct Pipe{
  int8_t x;
  int8_t y;
  int8_t w;
  int8_t h;

};

int8_t Button = 13;
Bird bird;
Pipe pipe;

int8_t birdsize = 7;

int score = 0;

int8_t pipeSpeed = 1;


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  
  display.display();
  display.fillScreen(0);
  pinMode(Button,INPUT);
  bird.w = birdsize;
  bird.h = birdsize;
  bird.x = 64;
  bird.y = 32;
  
  pipe.w = 20;
  pipe.h = 40;
  pipe.x = 50;  
  pipe.y = 40;
}

void loop() {
  // put your main code here, to run repeatedly:


if(checkOverlap(bird,pipe)==true || bird.y+bird.h >= 64){
restart();
}

DrawBird();
DrawGUI();

Serial.println(checkOverlap(bird,pipe));

}

void DrawBird(){
display.drawRect(bird.x,bird.y,bird.w,bird.h,SSD1306_WHITE);
if(bird.y < (64-bird.h)){
  bird.y += Gravity;

}
if((digitalRead(Button)|| Serial.read() =='e') && bird.y > 0){
for(int8_t i=0;i<=flapPower;i+=flapPower){
bird.y -= flapPower;
display.clearDisplay();

UpdatePipe(pipeSpeed);
DrawGUI();
display.drawRect(pipe.x,pipe.y,pipe.w,pipe.h,SSD1306_WHITE);
display.drawRect(bird.x,bird.y,bird.w,bird.h,SSD1306_WHITE);
display.drawFastHLine(0, 63, 128, SSD1306_WHITE);

display.display();
}
}

UpdatePipe(pipeSpeed);
display.drawRect(pipe.x,pipe.y,pipe.w,pipe.h,SSD1306_WHITE);
display.drawFastHLine(0, 63, 128, SSD1306_WHITE);
display.display();

display.clearDisplay();
}

void UpdatePipe(int pipeSpeed){
    pipe.x -= pipeSpeed;
    if(pipe.x < -pipe.w){
    ReDrawPipe();  
    }
  }
void ReDrawPipe(){
    pipe.x = 120;
    pipe.y = random(-50,64);
  }

void DrawScoreboard(){
  display.setCursor(10,5);
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);  
  display.print(score);
  if(bird.x == round(pipe.x+pipe.w/2)) {
    score += 1;
    if(score % 5 == 0){
    pipeSpeed += score/5;
  }
  }
  
}
void DrawGUI(){
  DrawScoreboard();
}

bool checkOverlap(Bird bird,Pipe pipe){

if((pipe.x<(bird.x+bird.w) && bird.x<(pipe.x+pipe.w)) && (pipe.y<(bird.y+bird.h) && bird.y<(pipe.y+pipe.h))){
  return true;
}
return false;

}

void restart(){
    bird.w = birdsize;
    bird.h = birdsize;
    bird.x = 64;
    bird.y = 32;
    score = 0;
    pipeSpeed = 1;
    pipe.w = 20;
    pipe.h = 40;
    pipe.x = 120;  
    pipe.y = 40;
    Serial.println("Reset");
}