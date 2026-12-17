#pragma mark - Depend ESP8266Audio and ESP8266_Spiram libraries

#include <M5Stack.h>

#include <string> 
//#include <iostream> 
//#include <dummy.h>
#include <SPI.h>
#include <SD.h>
#include "AudioFileSourceSD.h"
#include "AudioFileSourceID3.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2S.h"
#include "AudioGeneratorWAV.h"

AudioGeneratorMP3 *mp3;
AudioFileSourceSD *file;
AudioOutputI2S *out;
AudioFileSourceID3 *id3;
AudioGeneratorWAV *wav;

File root;

bool wasInit = false;
String rdir[80];
//////////////////////////////////////////////////////////////////
void printDirectory(File dir) {
  int rid=0;
  while (true) {
    
    File entry =  dir.openNextFile();
    if (! entry) {
      // no more files
      break;
    }
    
    /*
    if (entry.isDirectory()) {
      printDirectory(entry);
    }*/
    rdir[rid]=entry.name();
    rid++;
    entry.close();
  }
  rid = 0;
}
//////////////////////////////////////////////////////////////////////////
int pid = 0;

float pi = 3.1415;
///
float s = 0;
float m = 0;
float h = 0;
int ss = 0;
int mm = 0;
int hh = 0;
///
String symbols = ".1234567890=*/+-^>";
String symbol;
int i = 0;
String output;
///
float c_r = 115;
float c_x = 160;
float c_y = 120;
///
int mni = 0;
bool clck = 1;
bool mn = 0;
bool clcltr = 0;
bool sett = 0;
bool mpon = 0;
///
///settings define//////////
long txt_main_col = WHITE;
long txt_unmain_col = GREEN;
long back_col = BLACK;

long clock_main_col = WHITE;
long clock_unmain_col = RED;

long all_col = WHITE;
/////////////
bool findSign(String zzz, String sign, String &a, String &b){
  int pos = zzz.indexOf(sign);
  if (pos < 0) return false;
  a = zzz.substring(0,pos);
  b = zzz.substring(pos+1);
  return true;
}
//findSign//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define S_NO_SIGN -1
#define S_MULT  0
#define S_DIV   1
#define S_PLUS  2
#define S_MINUS 3 
#define S_POW   4
#define S_SQRT  5
#define S_MAX_NUM 6
String signs[S_MAX_NUM] = {"*", "/", "+", "-", "^",">"};
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
String calculate(String zzz)
{
  String a = ""; String b = "";
  float aa, bb, res;
  int sss = S_NO_SIGN;
  for (int i=0; i<S_MAX_NUM; i++)
    if (findSign(zzz,signs[i], a, b))
     {
      sss = i;
      aa = a.toFloat();
      bb = b.toFloat();
     }
switch (sss) 
{
  case S_MULT: return String (aa*bb);
  case S_DIV:  if (bb!=0) return String (aa/bb); else return "Error: Div 0";
  case S_PLUS: return String(aa+bb);
  case S_MINUS: return String(aa-bb);
  case S_POW: return String(pow(aa,bb));
  case S_SQRT: return String(sqrt(aa));
  case S_NO_SIGN: 
  default:
  return "Error: Operation";
}
}
//calculate end///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void setup() {
  M5.begin();
  M5.Power.begin();
  SD.begin();
  root = SD.open("/");
}
//SETUP END//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void cr(){
  ///setup
  if(clck){
    c_r = 115;
    c_x = 160;
    c_y = 120;
    if(M5.BtnA.read()&&M5.BtnB.pressedFor(1000)) hh -= 1000*60*60;
    if(M5.BtnC.read()&&M5.BtnB.pressedFor(1000)){
      mm -= 1000*60;
      hh -= 1000*60;
    }
  }else{
    c_r = 20;
    if(mn){
      c_x = 160;
      c_y = 120;
    }else{
      c_x = 295;
      c_y = 215;
    }
  }
  s = ((millis()-ss) % (1000*60))/1000;
  m = (((millis()-mm) % (1000*60*60))/(1000*60));
  h = (((millis()-hh) % (1000*60*60*12))/(1000*60*60));
  ///setupend
  M5.Lcd.fillRect(c_x-c_r, c_y-c_r, c_r*2, c_r*2, back_col);
  M5.Lcd.drawCircle(c_x, c_y, c_r, clock_main_col);
  
  float h_a = (h * pi / 6);
  int h_y = -floor(c_r/4*3 * cos(h_a));
  int h_x = floor(c_r/4*3 * sin(h_a));
  int hx1, hx2, hy1, hy2;
  if(h_x < c_x){
    hx1 = h_x + c_x;
    hx2 = c_x;
  }else{
    hx1 = c_x;
    hx2 = h_x + c_x;
  }
  if(h_y < c_y){
    hy1 = h_y + c_y;
    hy2 = c_y;
  }else{
    hy1 = c_y;
    hy2 = h_y + c_y;
  }
  M5.Lcd.drawLine(hx1, hy1, hx2, hy2, clock_main_col);
  ///hours
  float m_a = (m * pi / 30);
  int m_y = -floor(c_r * cos(m_a));
  int m_x = floor(c_r * sin(m_a));
  int mx1, mx2, my1, my2;
  if(m_x < c_x){
    mx1 = m_x + c_x;
    mx2 = c_x;
  }else{
    mx1 = c_x;
    mx2 = m_x + c_x;
  }
  if(m_y < c_y){
    my1 = m_y + c_y;
    my2 = c_y;
  }else{
    my1 = c_y;
    my2 = m_y + c_y;
  }
  M5.Lcd.drawLine(mx1, my1, mx2, my2, clock_main_col);
  ///minutes
  float s_a = (s * pi / 30);
  int s_y = -floor(c_r * cos(s_a));
  int s_x = floor(c_r * sin(s_a));
  int sx1, sx2, sy1, sy2;
  if(s_x < c_x){
    sx1 = s_x + c_x;
    sx2 = c_x;
  }else{
    sx1 = c_x;
    sx2 = s_x + c_x;
  }
  if(s_y < c_y){
    sy1 = s_y + c_y;
    sy2 = c_y;
  }else{
    sy1 = c_y;
    sy2 = s_y + c_y;
  }
  M5.Lcd.drawLine(sx1, sy1, sx2, sy2, clock_unmain_col);
  ///seconds
  if(clck){
  int ii = 0;
  while(ii<12){
  float d_a = (ii * pi / 6);
  int d_y = -floor(c_r * cos(d_a));
  int d_x = floor(c_r * sin(d_a));
  int dx, dy;
    dx = d_x + c_x;
    dy = d_y + c_y;
  M5.Lcd.fillCircle(dx, dy, 3, clock_main_col);
  ii++;
  }
  }
  //////////////////////////////////////////////////////
  M5.Lcd.fillCircle(c_x, c_y, floor(c_r / 10), clock_unmain_col);
}

//clock end//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void calc(){
  M5.Lcd.fillScreen(back_col);
  symbol = String(symbols[i]);
  M5.Lcd.setCursor(10,120);
  M5.Lcd.setTextSize(5);
  M5.Lcd.setTextColor(txt_unmain_col);
  int iii = 0;
  while(iii<i){
    M5.Lcd.print(String(symbols[iii]));
    iii++;
  }
  M5.Lcd.setTextColor(txt_main_col);
  M5.Lcd.print(symbol);
  M5.Lcd.setTextColor(txt_unmain_col);
  iii++;
  while(iii<symbols.length()){
    M5.Lcd.print(String(symbols[iii]));
    iii++;
  }

  if(M5.BtnA.read()&&!M5.BtnB.read()&&!M5.BtnC.read()){
    i--;
    if(i < 0) i = symbols.length()-1;
    if(i >= symbols.length()) i = 0;
  }

  if(!M5.BtnA.read()&&!M5.BtnB.read()&&M5.BtnC.read()){
    i++;
    if(i < 0) i = symbols.length()-1;
    if(i >= symbols.length()) i = 0;
  }

  if(!M5.BtnA.read()&&M5.BtnB.read()&&!M5.BtnC.read()){
    if(symbol == String("=")) output = calculate(output);
    else output+= symbol;
    delay(1000);
  }
  if(!M5.BtnA.read()&&M5.BtnB.pressedFor(1000)&&!M5.BtnC.read()){
    output = "";
    i = 0;
  }
  if(i < 0) i = symbols.length()-1;
  if(i >= symbols.length()) i = 0;
  M5.Lcd.setTextSize(2);
  M5.Lcd.setTextColor(txt_main_col);
  M5.Lcd.setCursor(5,5);
  M5.Lcd.print(output);
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int seti = 0;
///
void settings(){
  M5.Lcd.fillScreen(back_col);
  M5.Lcd.setCursor(10,100);
  M5.Lcd.setTextSize(5);
  M5.Lcd.setTextColor(txt_main_col);
  M5.Lcd.println("theme");
  if(M5.BtnB.wasPressed()){
       if(back_col == BLACK){
        back_col = WHITE;
        txt_main_col = BLACK;
        clock_main_col = BLACK;
        all_col = BLACK;
      }else{
        back_col = BLACK;
        txt_main_col = WHITE;
        clock_main_col = WHITE;
        all_col = WHITE;
      }
  }
}
///Settings end/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void player(){
  printDirectory(root);
  if(M5.BtnA.wasPressed()){
    pid--;
    if(pid<0) pid = 0; 
    else {
      M5.Lcd.fillScreen(back_col);
      M5.Lcd.setCursor(0,10);
      M5.Lcd.setTextColor(txt_main_col);
      M5.Lcd.setTextSize(3);
      M5.Lcd.print(rdir[pid]);
    }
  }
  if(M5.BtnC.wasPressed()){
    pid++;
    M5.Lcd.fillScreen(back_col);
    M5.Lcd.setCursor(0,10);
    M5.Lcd.setTextColor(txt_main_col);
    M5.Lcd.setTextSize(3);
    M5.Lcd.print(rdir[pid]);
  }
  String filen = rdir[pid];
  String ftype = filen.substring(filen.length()-3,filen.length());
  if(M5.BtnB.wasPressed()&&!wasInit)
  {
    M5.Lcd.fillRect(125,120, 195,200, back_col);
    M5.Lcd.fillTriangle(125,200, 125,120, 195,160, all_col);
    file = new AudioFileSourceSD(String(filen).c_str());
    id3 = new AudioFileSourceID3(file);
    out = new AudioOutputI2S(0, 1); // Output to builtInDAC
    out->SetOutputModeMono(true);
    if(ftype=="mp3"){
    mp3 = new AudioGeneratorMP3();
    mp3->begin(id3, out);
    }else if(ftype=="wav"){
      wav = new AudioGeneratorWAV();
      wav->begin(file, out);
    }
    wasInit = true;
  }
  if (wasInit)
  {
    if(ftype=="mp3"){
    while(mp3->isRunning()&&!M5.BtnB.wasPressed()){
      if(millis()%1000){
        M5.update();
        cr();
      }
  if (mp3->isRunning()&&!M5.BtnB.wasPressed())
   {
    if (!mp3->loop())mp3->stop(); 
   }else 
  {
    if(M5.BtnB.wasPressed()) mp3->stop();
    M5.Lcd.fillRect(125,120, 195,200, back_col);
    M5.Lcd.fillRect(125,120, 195,200, all_col);
    delay(10);
    delete (file);
    delete (id3);
    delete (out);
    delete (mp3);
    wasInit = false;
  }
    }
   }else if(ftype=="wav"){
    while(wav->isRunning()&&!M5.BtnB.wasPressed()){
      if(millis()%1000){
        M5.update();
        cr();
      }
  if (wav->isRunning()&&!M5.BtnB.wasPressed())
   {
    if (!wav->loop())wav->stop(); 
   }else 
  {
    if(M5.BtnB.wasPressed()) wav->stop();
    M5.Lcd.fillRect(125,120, 195,200, back_col);
    M5.Lcd.fillRect(125,120, 195,200, all_col);
    delay(10);
    delete (file);
    delete (id3);
    delete (out);
    delete (wav);
    wasInit = false;
  }
    }
   }
  }
}
///player end////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void loop() {
  M5.update();

  if(M5.BtnA.pressedFor(1000)&&M5.BtnC.pressedFor(1000)){
    if(!mn){
    mn = 1;
    clck = 0;
    clcltr = 0;
    sett = 0;
    mpon = 0;
    M5.Lcd.fillScreen(back_col);
  }
  }
  ///mn clcltr
  if(mn){
    M5.Lcd.fillScreen(back_col);
    M5.Lcd.fillRect(90, 100, 40, 40, all_col);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setTextColor(RED);
    M5.Lcd.setCursor(90,105);
    M5.Lcd.drawString("-",95,105);
    M5.Lcd.drawString("X",112,105);
    M5.Lcd.drawString("+",95,122);
    M5.Lcd.drawString("=",112,122);
    M5.Lcd.drawRect(mni*50+35, 95, 50, 50, GREEN);
    
    M5.Lcd.fillCircle(210,120,16, all_col);
    M5.Lcd.fillCircle(210,120,10, back_col); 
    M5.Lcd.fillTriangle(204,135, 210,140, 216,135, all_col);
    M5.Lcd.fillTriangle(224,126, 224,134, 216,135, all_col);
    M5.Lcd.fillTriangle(224,126, 230,120, 224,114, all_col);
    M5.Lcd.fillTriangle(216,104, 224,106, 224,114, all_col);
    M5.Lcd.fillTriangle(216,104, 210,100, 204,106, all_col);
    M5.Lcd.fillTriangle(196,114, 196,106, 204,106, all_col);
    M5.Lcd.fillTriangle(196,114, 190,120, 196,126, all_col);
    M5.Lcd.fillTriangle(204,135, 196,134, 196,126, all_col);

    M5.Lcd.fillTriangle(240,140, 240,100, 280,120, all_col);
    
    if(M5.BtnA.wasPressed()){
      mni--;
      if(mni<0){
        mni = 4;
      }
    }
    if(M5.BtnC.wasPressed()){
      mni++;
      if(mni>4){
        mni = 0;
      }
    }
  }

  if(M5.BtnB.pressedFor(1000)){
    M5.Lcd.fillScreen(back_col);
    if(mni == 2) clck = 1;
    if(mni == 1) clcltr = 1;
    if(mni == 3) sett = 1;
    if(mni == 4) mpon = 1;
    mn = 0;
  }
  //ending
  if(mpon) player(); 
  if(clcltr) calc();
  if(sett) settings();
  cr();
  if(clck) delay(900);
  delay(100);
}
////END////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
