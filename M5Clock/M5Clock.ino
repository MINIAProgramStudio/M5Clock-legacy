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

#include <Preferences.h>

#include <WiFi.h>
#include "time.h"
#include <WiFiMulti.h>

WiFiMulti WiFiMulti;

File root;

Preferences preferences;

TaskHandle_t player_task;
TaskHandle_t player_start;
int s2020 = 0;
int s_a_s = (int)(millis()/1000);

int tmr_i = 1;

int s_mill0=0;
int s_mill1=0;
int s_mill_delta=0;

int t_0;
int t_1;
int t_d;

int b_m;
int b_on;

bool scndmr_on = 0;
bool tmr_on = 0;


bool wasInit = false;
String rdir[80];
//////////////////////////////////////////////////////////////////
uint16_t getColor(uint16_t r,uint16_t g,uint16_t b)
{
 return (r<<11)|(g<<5)|b; 
}

void printDirectory(File dir) {
  int rid=0;
  while (rid<80) {
    
    File entry =  dir.openNextFile();
    if (! entry) {
      // no more files
      rdir[rid] = "NULL";
    }else{
    if(rid==7) rid++;
    rdir[rid]=entry.name();
    rid++;
    entry.close();
    }
  }
  rid = 0;
}
//////////////////////////////////////////////////////////////////////////
int pid = 0;

float pi = 3.1415;
///
int seconds;
int s = 0;
int m = 0;
int h = 0;
int ss = 0;
int mm = 0;
int hh = 0;
String strh;
String strm;
String strs;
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
int mni = 2;
bool clck = 1;
bool mn = 0;
bool clcltr = 0;
bool sett = 0;
bool mpon = 0;
bool tmr = 0;
///
///settings define//////////
long txt_main_col = WHITE;
long txt_unmain_col = getColor(5, 63, 5);;
long back_col = BLACK;

long clock_main_col = WHITE;
long clock_unmain_col = getColor(31, 5, 5);;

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
  case S_MULT: return String (aa*bb); break;
  case S_DIV:  if (bb!=0) return String (aa/bb); else return "Error: Div 0"; break;
  case S_PLUS: return String(aa+bb); break;
  case S_MINUS: return String(aa-bb); break;
  case S_POW: return String(pow(aa,bb)); break;
  case S_SQRT: return String(sqrt(aa)); break;
  case S_NO_SIGN: 
  default:
  return "Error: Operation";
}
}
//calculate end///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void r2020(){
  bool r2020_ = true;
  int s2020x = 60*60*24*30*12;
  while(r2020_){
    M5.Lcd.fillScreen(back_col);
    M5.Lcd.setCursor(10,10);
    M5.Lcd.setTextColor(txt_main_col);
    M5.Lcd.setTextSize(5);
    M5.Lcd.print((int)((s2020%(60*60*24*30*12*50))/(60*60*24*30*12))+2020);
    M5.Lcd.print(".");
    M5.Lcd.print((int)((s2020%(60*60*24*30*12))/(60*60*24*30)));
    M5.Lcd.print(".");
    M5.Lcd.println((int)((s2020%(60*60*24*30))/(60*60*24)));
    M5.Lcd.print("   ");
    M5.Lcd.print((int)((s2020%(60*60*24))/(60*60)));
    M5.Lcd.print(":");
    M5.Lcd.print((int)((s2020%(60*60))/60));
    M5.update();
    if(M5.BtnA.isPressed()&&s2020>s2020x-1){
      s2020-=s2020x;
    }
    if(M5.BtnB.wasPressed()){
      switch(s2020x){
        case 60*60*24*30*12: s2020x =60*60*24*30; break;
        case 60*60*24*30: s2020x =60*60*24; break;
        case 60*60*24: s2020x =60*60; break;
        case 60*60: s2020x =60; break;
        case 60: s2020x = 1; break;
        case 1: r2020_ = false; break;
      }
    }
    if(M5.BtnC.isPressed()&&s2020<60*60*24*30*12*50){
      s2020+=s2020x;
    }
    delay(250);
    s_a_s = (int)(millis()/1000);
    mm = (int)((s2020%(60*60))/(60));
    hh = (int)((s2020%(60*60*24))/(60*60));
  }
  M5.Lcd.fillScreen(back_col);
}

void logo(){
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setCursor(140,110);
  M5.Lcd.setTextSize(10);
  M5.Lcd.setTextColor(GREEN);
  M5.Lcd.print("M");
  M5.Lcd.setCursor(140,60);
  M5.Lcd.setTextSize(10);
  M5.Lcd.setTextColor(GREEN);
  M5.Lcd.print("!");
  delay(1000);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void setup() {
  M5.begin();
  M5.Power.begin();
  SD.begin();
  root = SD.open("/");
  logo();
  preferences.begin("time", false);
  s2020 = preferences.getUInt("time", 0);
  preferences.end();
  //r2020();
  //wifi_r("<ssid>", "<password>");
  delay(150);
  //xTaskCreatePinnedToCore(
    //                player,   /* Функция задачи */
      //              "player_task",     /* Название задачи */
        //            110000,       /* Размер стека задачи */
          //          NULL,        /* Параметр задачи */
            //        0,           /* Приоритет задачи */
              //      NULL,      /* Идентификатор задачи,чтобы ее можно было отслеживать */
                //    0);   
}
//SETUP END//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void drawClock(int inpx, int inpy, int inr, int inh, int inm, int ins){
  M5.Lcd.fillRect(inpx-inr, inpy-inr, inr*2, inr*2, back_col);
  M5.Lcd.drawCircle(inpx, inpy, inr, clock_main_col);
  
  float h_a = ((inh) * pi / 6);
  int h_y = -floor(inr/4*3 * cos(h_a));
  int h_x = floor(inr/4*3 * sin(h_a));
  int hx1, hx2, hy1, hy2;
  if(h_x < inpx){
    hx1 = h_x + inpx;
    hx2 = inpx;
  }else{
    hx1 = inpx;
    hx2 = h_x + inpx;
  }
  if(h_y < inpy){
    hy1 = h_y + inpy;
    hy2 = inpy;
  }else{
    hy1 = inpy;
    hy2 = h_y + inpy;
  }
  M5.Lcd.drawLine(hx1, hy1, hx2, hy2, clock_main_col);
  ///hours
  float m_a = (inm * pi / 30);
  int m_y = -floor(inr * cos(m_a));
  int m_x = floor(inr * sin(m_a));
  int mx1, mx2, my1, my2;
  if(m_x < inpx){
    mx1 = m_x + inpx;
    mx2 = inpx;
  }else{
    mx1 = inpx;
    mx2 = m_x + inpx;
  }
  if(m_y < inpy){
    my1 = m_y + inpy;
    my2 = inpy;
  }else{
    my1 = inpy;
    my2 = m_y + inpy;
  }
  M5.Lcd.drawLine(mx1, my1, mx2, my2, clock_main_col);
  ///minutes
  float s_a = (ins * pi / 30);
  int s_y = -floor(inr * cos(s_a));
  int s_x = floor(inr * sin(s_a));
  int sx1, sx2, sy1, sy2;
  if(s_x < inpx){
    sx1 = s_x + inpx;
    sx2 = inpx;
  }else{
    sx1 = inpx;
    sx2 = s_x + inpx;
  }
  if(s_y < inpy){
    sy1 = s_y + inpy;
    sy2 = inpy;
  }else{
    sy1 = inpy;
    sy2 = s_y + inpy;
  }
  M5.Lcd.drawLine(sx1, sy1, sx2, sy2, clock_unmain_col);
  ///seconds
  if(clck){
  int ii = 0;
  while(ii<12){
  float d_a = (ii * pi / 6);
  int d_y = -floor(inr * cos(d_a));
  int d_x = floor(inr * sin(d_a));
  int dx, dy;
    dx = d_x + c_x;
    dy = d_y + c_y;
  M5.Lcd.fillCircle(dx, dy, 3, clock_main_col);
  ii++;
  }
  }
  //////////////////////////////////////////////////////
  if(b_on){
    M5.Lcd.fillCircle(c_x, c_y, floor(c_r / 10), GREEN);
  }else{
    M5.Lcd.fillCircle(c_x, c_y, floor(c_r / 10), RED);
  }
}
///drawClock end//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void cr(){
  ///setup
  if(clck){
    c_r = 90;
    c_x = 160;
    c_y = 92;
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
  s_a_s = (int)(millis()/1000);
  s = s_a_s%60;
  m = floor(((s_a_s+mm*60) % (60*60))/60);
  h = floor(((s_a_s+hh*60*60) % (60*60*24))/(60*60));
  seconds = h*60*60 + m*60 + s;
  
  if(h>9) strh = String(h); else strh = "0"+String(h);
  if(m>9) strm = String(m); else strm = "0"+String(m);
  if(s>9) strs = String(s); else strs = "0"+String(s);
  
  ///setupend
  
  
  if(clck){
    M5.Lcd.fillRect(40,200, 320,240, back_col);
    M5.Lcd.setTextColor(txt_main_col);
    M5.Lcd.setTextSize(5);
    M5.Lcd.setCursor(40,200);
    M5.Lcd.print(strh+":"+strm+":"+strs);
  }
  
  drawClock(c_x,c_y,c_r, h,m,s);
    preferences.begin("time", false);
    s2020 = preferences.putUInt("time", 0);
    preferences.end();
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

bool wifi_r(char* ssid, char* pass){
  if(WiFi.status() ==WL_CONNECTED){
    WiFi.disconnect(true);
  }
  delay(500);
  WiFi.begin(ssid, pass);
  int wfi = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    if(wfi > 20){
      return false;
    }else{
      wfi++;
    }
  }
  return true;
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
    seti+=1;
    if(seti>15) seti = 0;
     back_col = getColor(seti*2, seti*4, seti*2);
     txt_main_col = getColor((15-seti)*2, (15-seti)*4, (15-seti)*2);
     clock_main_col = getColor((15-seti)*2, (15-seti)*4, (15-seti)*2);
     all_col = getColor((15-seti)*2, (15-seti)*4, (15-seti)*2);
    if(seti>7){
      txt_unmain_col = getColor(0, 16, 0);
      clock_unmain_col = getColor(8, 0, 0);
    }else{
      txt_unmain_col = getColor(0, 63, 0);
      clock_unmain_col = getColor(31, 0, 0);
    }
  }
}
///Settings end/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void player(){//void * pvParameters
  AudioGeneratorMP3 *mp3;
  AudioFileSourceSD *file;
  AudioOutputI2S *out;
  AudioFileSourceID3 *id3;
  AudioGeneratorWAV *wav;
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
    //if(rdir[pid]=="")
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
  if (mp3->isRunning()&&!M5.BtnB.wasPressed()){
    if (!mp3->loop()){
      mp3->stop();
      wasInit = false; 
    }
   }else{
    if(M5.BtnB.wasPressed()) mp3->stop();
    M5.Lcd.fillRect(125,120, 30,30, back_col);
    M5.Lcd.fillRect(125,120, 30,30, all_col);
    delay(10);
    delete (file);
    delete (id3);
    delete (out);
    delete (mp3);
    delete (wav);
    wasInit = false;
  }
    }
   }else if(ftype=="wav"){
    while(wav->isRunning()&&!M5.BtnB.wasPressed()){
      if(millis()%1000){
        M5.update();
        cr();
      }
  if (wav->isRunning()&&!M5.BtnB.wasPressed()){
    if (!wav->loop()){
      wav->stop(); 
      wasInit = false;
    }
   }else{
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


void timer(){
  
  if(M5.BtnA.wasPressed()&&M5.BtnB.wasPressed()&&!M5.BtnC.wasPressed()&&tmr_i>0){
    tmr_i--; 
    M5.Lcd.fillScreen(back_col);
    }
  if(!M5.BtnA.wasPressed()&&M5.BtnB.wasPressed()&&M5.BtnC.wasPressed()&&tmr_i<2){ 
    tmr_i++; 
    M5.Lcd.fillScreen(back_col);
    }

    
  //начало секундомера
  if(tmr_i==1){
    if(!M5.BtnA.wasPressed()&&M5.BtnB.wasPressed()&&!M5.BtnC.wasPressed()&&!scndmr_on){
      scndmr_on = 1;
      s_mill0 = millis()-s_mill_delta;
      delay(100);
      M5.update();
    }
    if(M5.BtnA.wasPressed()&&!M5.BtnB.wasPressed()&&!M5.BtnC.wasPressed()&&!scndmr_on){
      s_mill1 = millis();
      s_mill_delta = 0;
      s_mill0 = millis();
      delay(100);
      M5.update();
    }
    if(scndmr_on){
      s_mill1 = millis();
      s_mill_delta = s_mill1-s_mill0;
      M5.Lcd.setTextColor(txt_main_col);
      M5.Lcd.fillRect(0,0, 320,50, back_col);
      M5.Lcd.setTextSize(5);
      M5.Lcd.setCursor(0,0);
      M5.Lcd.print(String(floor((s_mill_delta%(1000*60*60*24))/(1000*60*60))).substring(0,String(floor((s_mill_delta%(1000*60*60))/(1000*60))).length()-3)+":"+String(floor(s_mill_delta%(1000*60*60)/(1000*60))).substring(0,String(floor((s_mill_delta%(1000*60*60))/(1000*60))).length()-3)+":"+String(floor((s_mill_delta%(1000*60))/1000)).substring(0,String(floor((s_mill_delta%(1000*60))/1000)).length()-3)+".");
      M5.Lcd.setTextColor(txt_unmain_col);
      M5.Lcd.print(String(floor((s_mill_delta%1000)/10)).substring(0,String(floor((s_mill_delta%1000)/10)).length()-3));
      drawClock(160,150,80, floor((s_mill_delta%(1000*60*60*24))/(1000*60*60)), floor(s_mill_delta%(1000*60*60)/(1000*60)), floor((s_mill_delta%(1000*60))/1000));
      if(!M5.BtnA.wasPressed()&&M5.BtnB.wasPressed()&&!M5.BtnC.wasPressed()){
        scndmr_on = 0;
      }
    }else if(s_mill_delta == 0){
      s_mill_delta = s_mill1-s_mill0;
      M5.Lcd.setTextColor(txt_main_col);
      M5.Lcd.fillRect(0,0, 320,50, back_col);
      M5.Lcd.setTextSize(5);
      M5.Lcd.setCursor(0,0);
      M5.Lcd.print(String(floor(s_mill_delta%(1000*60*60*24)/(1000*60*60))).substring(0,String(floor((s_mill_delta%(1000*60*60))/(1000*60))).length()-3)+":"+String(floor(s_mill_delta%(1000*60*60)/(1000*60))).substring(0,String(floor((s_mill_delta%(1000*60*60))/(1000*60))).length()-3)+":"+String(floor((s_mill_delta%(1000*60))/1000)).substring(0,String(floor((s_mill_delta%(1000*60))/1000)).length()-3)+".");
      M5.Lcd.setTextColor(txt_unmain_col);
      M5.Lcd.print(String(floor((s_mill_delta%1000)/10)).substring(0,String(floor((s_mill_delta%1000)/10)).length()-3));
    }
  }
  //конец секундомера
  //начало таймера
  if(tmr_i == 0){
      M5.Lcd.setTextColor(txt_main_col);
      M5.Lcd.fillRect(0,0, 320,50, back_col);
      M5.Lcd.setTextSize(5);
      M5.Lcd.setCursor(0,0);
      if(M5.BtnA.isPressed()&&!M5.BtnB.wasPressed()&&!M5.BtnC.wasPressed()&&t_d>0&&!tmr_on){
        t_d -=1;
        M5.Lcd.fillScreen(back_col);
      }
      if(!M5.BtnA.wasPressed()&&!M5.BtnB.wasPressed()&&M5.BtnC.isPressed()&&!tmr_on){
        t_d +=1;
        M5.Lcd.fillScreen(back_col);
      }
      if(!tmr_on){
        M5.Lcd.print(String(floor(t_d%3600)/60).substring(0,String(floor(t_d%3600)/60).length()-3)+":"+String(t_d%60)+":00");
        drawClock(160,150,80, floor((t_d%3600)/60), t_d%60, 0);
      }
      if(!tmr_on&&M5.BtnB.pressedFor(1000)&&!M5.BtnA.isPressed()&&!M5.BtnC.isPressed()){
        t_0 = millis();
        t_1 = millis()+t_d*1000*60;
        tmr_on = 1;
      }
      if(tmr_on){
        M5.Lcd.setTextColor(txt_main_col);
        M5.Lcd.fillRect(0,0, 320,50, back_col);
        M5.Lcd.setTextSize(5);
        M5.Lcd.setCursor(0,0);
        t_0 = millis();
        t_d = t_1 - t_0;
        int th = floor((t_d%(1000*60*60*24))/(1000*60*60));
        int tm = floor((t_d%(60*60*1000))/(60*1000));
        int ts = floor((t_d%(60*1000))/1000);
        M5.Lcd.print(String(th)+":"+String(tm)+":"+String(ts));
        drawClock(160,150,80, th, tm, ts);
        delay(1000);
        M5.update();
        if(M5.BtnB.pressedFor(1000)&&!M5.BtnA.isPressed()&&!M5.BtnC.isPressed()){
          tmr_on = 0;
          t_0 = 0;
          t_1 = 0;
          t_d = 0;
          delay(100);
          M5.update();
        }
      }
  }
  //конец таймера
  //начало будильника
  if(tmr_i == 2){
    if(!b_on&&M5.BtnA.isPressed()&&!M5.BtnB.isPressed()&&!M5.BtnC.isPressed()&&b_m>0)b_m--;
    if(!b_on&&!M5.BtnA.isPressed()&&!M5.BtnB.isPressed()&&M5.BtnC.isPressed()&&b_m<60*24)b_m++;
    drawClock(160,150,80, (b_m%(60*24))/60, b_m%60, 0);
    M5.Lcd.fillRect(100,0, 400,50, back_col);
    M5.Lcd.setTextColor(txt_main_col);
    M5.Lcd.setTextSize(5);
    M5.Lcd.setCursor(100,0);
    M5.Lcd.print(String(int(floor((b_m%(60*24))/60)))+":"+String(b_m%60));
    if(!M5.BtnA.isPressed()&&M5.BtnB.wasPressed()&&!M5.BtnC.isPressed()) {
      if(b_on){
        b_on = 0;
      }else{
      b_on = 1;
      }
    }
    if(b_on){
      M5.Lcd.fillCircle(160,150,16, GREEN);
    }else{
      M5.Lcd.fillCircle(160,150,16, RED);
    }
  }
  //конец будильника
}
///timer end
void loop() {
  M5.update();

  if(M5.BtnA.pressedFor(1000)&&M5.BtnC.pressedFor(1000)){
    if(!mn){
    mn = 1;
    clck = 0;
    clcltr = 0;
    sett = 0;
    mpon = 0;
    tmr = 0;
    M5.Lcd.fillScreen(back_col);
  }
  }
  ///mn clcltr
  if(mn){
    M5.Lcd.fillScreen(back_col);
    M5.Lcd.fillRect(90, 100, 40, 40, all_col);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setTextColor(clock_unmain_col);
    M5.Lcd.setCursor(90,105);
    M5.Lcd.drawString("-",95,105);
    M5.Lcd.drawString("X",112,105);
    M5.Lcd.drawString("+",95,122);
    M5.Lcd.drawString("=",112,122);
    M5.Lcd.drawRect(mni*50+35, 95, 50, 50, txt_unmain_col);
    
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

    M5.Lcd.drawCircle(60,120, 20, all_col);
    M5.Lcd.fillTriangle(40,110, 40,100, 50,100, all_col);
    M5.Lcd.fillTriangle(70,100, 80,110, 80,100, all_col);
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
    if(mni == 0) tmr = 1;
    mn = 0;
  }
    //ending
  if(mpon){
    player();
    root = SD.open("/");
  }
  if(clcltr) calc();
  if(sett) settings();
  if(tmr) timer();
  if(tmr_on){
    if(millis()>t_1){
      while(!M5.BtnB.wasPressed()){
        M5.Speaker.tone(440);
        delay(100);
        M5.Speaker.mute();
        delay(100);
        M5.update();
      }
      M5.Speaker.mute();
      t_d = 0;
      t_0 = 0;
      t_1 = 0;
      tmr_on = 0;
    }
  }

  if(b_on&&b_m==(seconds%(60*60))/60){
    while(!M5.BtnB.wasPressed()){
        M5.Speaker.tone(440);
        delay(100);
        M5.Speaker.mute();
        delay(100);
        M5.update();
      }
      M5.Speaker.mute();
      b_on = 0;
  }
  
  cr();
  
  if(clck) delay(900);
  if(!(scndmr_on&&tmr_i==1&&tmr))delay(90);
  delay(10);
}
////END////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
