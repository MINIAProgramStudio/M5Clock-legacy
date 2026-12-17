#include "config.h"
TTGOClass *ttgo;

struct TBtnA{
  bool status = 0;
  bool pstatus = 0;
  int press = 0;
  bool wasPressed(){
    if(pstatus>status){
      return true;
    }else{
      return false;
    }
  };
  bool isPressed(){
    return status;
  };
  
  bool read(){
    return status;
  };
  bool pressedFor(int t){
    if(millis()-press>=t){
      return true;
    }else{
      return false;
    }
  }
};

struct TBtnB{
  bool status = 0;
  bool pstatus = 0;
  int press = 0;
  bool wasPressed(){
    if(pstatus>status){
      return true;
    }else{
      return false;
    }
  };
  bool isPressed(){
    return status;
  };
  
  bool read(){
    return status;
  };
  bool pressedFor(int t){
    if(millis()-press>=t){
      return true;
    }else{
      return false;
    }
  }
};

struct TBtnC{
  bool status = 0;
  bool pstatus = 0;
  int press = 0;
  bool wasPressed(){
    if(pstatus>status){
      return true;
    }else{
      return false;
    }
  };
  bool isPressed(){
    return status;
  };
  
  bool read(){
    return status;
  };
  bool pressedFor(int t){
    if(millis()-press>=t){
      return true;
    }else{
      return false;
    }
  }
};

struct TSpeaker{
    void tone(){
      digitalWrite(13, HIGH);
    };
    void mute(){
      digitalWrite(13, LOW);
    };
  };


struct TM5{
  TSpeaker Speaker;

  void update(){
    BtnA.pstatus=BtnA.status;
    BtnB.pstatus=BtnB.status;
    BtnC.pstatus=BtnC.status;
    int16_t x, y;
    if (ttgo->getTouch(x, y)) {
      if(x>0 && x < 240/3 &&y>240*0.75){
        BtnA.status = 1;
        if(BtnA.pstatus == 0){
          BtnA.press = millis();
        }
      }
      if(x>240/3 && x < 2*240/3 &&y>240*0.75){
        BtnB.status = 1;
        if(BtnB.pstatus == 0){
          BtnB.press = millis();
        }
      }
      if(x>2*240/3 && x < 240 &&y>240*0.75){
        BtnC.status = 1;
        if(BtnC.pstatus == 0){
          BtnC.press = millis();
        }
      }
    }
  };
  TBtnA BtnA;
  TBtnB BtnB;
  TBtnC BtnC;
} M5;

#include <ESPmDNS.h>

#pragma mark - Depend ESP8266Audio and ESP8266_Spiram libraries



#include <string.h> 
//#include <iostream> 
//#include <dummy.h>
#include <SPI.h>



#include <Preferences.h>

#include <WiFi.h>
#include <WiFiUdp.h>
#include "time.h"
#include <TimeLib.h>
#include <WiFiMulti.h>
#include <NTPClient.h>
WiFiMulti WiFiMulti;
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP);

TaskHandle_t Task_mp3;




Preferences preferences;










TaskHandle_t player_task;
TaskHandle_t player_start;
int s2020 = 0;
int last_save = 0;
int lcu = 0;
int s_a_s = (int)(millis()/1000);
int time_offSet = 2;

bool scr_ch = false;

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

float gain = 0.1;
bool wasInit = false;
bool is_play_on = false;
String rdir[80];
//////////////////////////////////////////////////////////////////
uint16_t getColor(uint16_t r,uint16_t g,uint16_t b)
{
 return (r<<11)|(g<<5)|b; 
}


//////////////////////////////////////////////////////////////////////////
int pid = 0;

const float pi = 3.1415;
///
int s = 0;
int m = 0;
int h = 0;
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
bool tmr = 0;
bool wifi_on = 0;
bool brz = 0;
///
#define WHITE getColor(255, 255, 255)
#define BLACK getColor(0, 0, 0)
#define GREEN getColor(0, 255, 0)
#define RED getColor(255, 0, 0)
///settings define//////////
long txt_main_col = getColor(255, 255, 255);
long txt_unmain_col = getColor(5, 63, 5);
long back_col = BLACK;

long clock_main_col = WHITE;
long clock_unmain_col = getColor(31, 5, 5);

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

void tres(){
  int r_i = 0;
  bool res_on = true;
  int y = 2021;
  int mnth = 1;
  int d = 1;
  int h = 12;
  int m = 30;
  setTime(h, m, 0, d, mnth, y);
  ttgo->tft->fillScreen(back_col);
  ttgo->tft->setCursor(10,10);
  ttgo->tft->setTextColor(txt_main_col);
  ttgo->tft->setTextSize(5);
  ttgo->tft->print(String(year()) + "." + String(month()) + "." + String(day()) + " " + String(hour()) + ":" + String(minute()));
  while(res_on == true){
    
    M5.update();
    if(M5.BtnA.isPressed()){
      switch(r_i){
        case 0:
          y--;
          if(y<1970){
            y = 1970;
          }
        break;
        case 1:
          mnth--;
          if(mnth < 1){
            mnth = 12;
          }
        break;
        case 2:
          d--;
          if(d < 1){
            d = 28;
          }
        break;
        case 3:
          h--;
          if(h < 0){
            h = 23;
          }
        break;
        case 4:
          m--;
          if(m < 0){
            m = 59;
          }
        break;
      }
      ttgo->tft->fillScreen(back_col);
      ttgo->tft->setCursor(10,10);
      ttgo->tft->setTextColor(txt_main_col);
      ttgo->tft->setTextSize(5);
      setTime(h, m, 0, d, mnth, y);
      ttgo->tft->print(String(year()) + "." + String(month()) + "." + String(day()) + " " + String(hour()) + ":" + String(minute()));
    }
    if(M5.BtnC.isPressed()){
      switch(r_i){
        case 0:
          y++;
        break;
        case 1:
          mnth++;
          if(mnth>12){
            mnth = 12;
          }
        break;
        case 2:
          d++;
          if(d > 28){
            switch(mnth){
              case 1:
                if(d > 31){
                  d = 1;
                }
              break;
              case 2: 
                if(d > 29 && y%4 == 0){
                  d = 1;
                }else if(d > 28){
                  d = 1;
                }
              break;
              case 3:
                if(d > 31){
                  d = 1;
                }
              break;
              case 4:
                if(d > 30){
                  d = 1;
                }
              break;
              case 5:
                if(d > 31){
                  d = 1;
                }
              break;
              case 6:
                if(d > 30){
                  d = 1;
                }
              break;
              case 7:
                if(d > 31){
                  d = 1;
                }
              break;
              case 8:
                if(d > 31){
                  d = 1;
                }
              break;
              case 9:
                if(d > 30){
                  d = 1;
                }
              break;
              case 10:
                if(d > 31){
                  d = 1;
                }
              break;
              case 11:
                if(d > 30){
                  d = 1;
                }
              break;
              case 12:
                if(d > 31){
                  d = 1;
                }
              break;
            }
            
          }
        break;
        case 3:
          h++;
        break;
        case 4:
          m++;
        break;
      }
      ttgo->tft->fillScreen(back_col);
      ttgo->tft->setCursor(10,10);
      ttgo->tft->setTextColor(txt_main_col);
      ttgo->tft->setTextSize(5);
      setTime(h, m, 0, d, mnth, y);
      ttgo->tft->print(String(year()) + "." + String(month()) + "." + String(day()) + " " + String(hour()) + ":" + String(minute()));
    }
    if(M5.BtnB.wasPressed()){
      if(r_i == 5){
        res_on = false;
      }else{
        r_i++;
      }
    }
    delay(100);
  }
  
  ttgo->tft->fillScreen(back_col);
  setTime(h, m, 0, d, mnth, y);
}

void logo(){
  ttgo->tft->fillScreen(BLACK);
  ttgo->tft->setCursor(140,110);
  ttgo->tft->setTextSize(10);
  ttgo->tft->setTextColor(GREEN);
  ttgo->tft->print("M");
  ttgo->tft->setCursor(140,60);
  ttgo->tft->setTextSize(10);
  ttgo->tft->setTextColor(GREEN);
  ttgo->tft->print("!");
  delay(2500);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void setup() {
  //pinMode(25, OUTPUT);
  //pinMode(26, OUTPUT);
  pinMode(13, OUTPUT);
  ttgo = TTGOClass::getWatch();
  ttgo->begin();
  ttgo->openBL();
  logo();
  setTime(0);
  //wifi_r("<ssid>", "<password>");
}
//SETUP END//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void drawClock(int inpx, int inpy, int inr, int inh, int inm, int ins){
  ttgo->tft->fillRect(inpx-inr, inpy-inr, inr*2, inr*2, back_col);
  ttgo->tft->drawCircle(inpx, inpy, inr, clock_main_col);
  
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
  ttgo->tft->drawLine(hx1, hy1, hx2, hy2, clock_main_col);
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
  ttgo->tft->drawLine(mx1, my1, mx2, my2, clock_main_col);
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
  ttgo->tft->drawLine(sx1, sy1, sx2, sy2, clock_unmain_col);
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
  ttgo->tft->fillCircle(dx, dy, 3, clock_main_col);
  ii++;
  }
  }
  //////////////////////////////////////////////////////
  if(b_on){
    ttgo->tft->fillCircle(c_x, c_y, floor(c_r / 10), GREEN);
  }else{
    ttgo->tft->fillCircle(c_x, c_y, floor(c_r / 10), RED);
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
      c_x = 160-(mni-2)*50;
      c_y = 120;
    }else{
      c_x = 295;
      c_y = 215;
    }
  }
  s_a_s = floor(millis()/1000);
  if(lcu < s_a_s || mn){
    lcu = s_a_s;
  
  if(int(hour())>9) strh = String(hour()); else strh = "0"+String(hour());
  if(int(minute())>9) strm = String(minute()); else strm = "0"+String(minute());
  if(int(second())>9) strs = String(second()); else strs = "0"+String(second());
  
  ///setupend
  
  
  if(clck){
    ttgo->tft->fillRect(40,200, 320,240, back_col);
    ttgo->tft->setTextColor(txt_main_col);
    ttgo->tft->setTextSize(5);
    ttgo->tft->setCursor(40,200);
    ttgo->tft->print(strh+":"+strm+":"+strs);
  }
  
  drawClock(c_x,c_y,c_r, int(hour()),int(minute()),int(second()));
  }
}

//clock end//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void calc(){
  ttgo->tft->fillScreen(back_col);
  symbol = String(symbols[i]);
  ttgo->tft->setCursor(10,120);
  ttgo->tft->setTextSize(5);
  ttgo->tft->setTextColor(txt_unmain_col);
  int iii = 0;
  while(iii<i){
    ttgo->tft->print(String(symbols[iii]));
    iii++;
  }
  ttgo->tft->setTextColor(txt_main_col);
  ttgo->tft->print(symbol);
  ttgo->tft->setTextColor(txt_unmain_col);
  iii++;
  while(iii<symbols.length()){
    ttgo->tft->print(String(symbols[iii]));
    iii++;
  }
  while(!(M5.BtnA.pressedFor(1000)&&M5.BtnC.pressedFor(1000)&&!M5.BtnB.isPressed())){
  //ttgo->tft->fillScreen(back_col);
  cr();
  M5.update();
  if(M5.BtnA.read()&&!M5.BtnB.read()&&!M5.BtnC.read()){
    i--;
    if(i < 0) i = symbols.length()-1;
    if(i >= symbols.length()) i = 0;
    symbol = String(symbols[i]);
    ttgo->tft->setCursor(10,120);
    ttgo->tft->setTextSize(5);
    ttgo->tft->setTextColor(txt_unmain_col);
    iii = 0;
    while(iii<i){
      ttgo->tft->print(String(symbols[iii]));
      iii++;
    }
    ttgo->tft->setTextColor(txt_main_col);
    ttgo->tft->print(symbol);
    ttgo->tft->setTextColor(txt_unmain_col);
    iii++;
    while(iii<symbols.length()){
      ttgo->tft->print(String(symbols[iii]));
      iii++;
    }
    ttgo->tft->setTextSize(2);
    ttgo->tft->setTextColor(txt_main_col);
    ttgo->tft->setCursor(5,5);
    ttgo->tft->print(output);
    delay(100);
  }

  if(!M5.BtnA.read()&&!M5.BtnB.read()&&M5.BtnC.read()){
    i++;
    if(i < 0) i = symbols.length()-1;
    if(i >= symbols.length()) i = 0;
    symbol = String(symbols[i]);
    ttgo->tft->setCursor(10,120);
    ttgo->tft->setTextSize(5);
    ttgo->tft->setTextColor(txt_unmain_col);
    iii = 0;
    while(iii<i){
      ttgo->tft->print(String(symbols[iii]));
      iii++;
    }
    ttgo->tft->setTextColor(txt_main_col);
    ttgo->tft->print(symbol);
    ttgo->tft->setTextColor(txt_unmain_col);
    iii++;
    while(iii<symbols.length()){
      ttgo->tft->print(String(symbols[iii]));
      iii++;
    }
    ttgo->tft->setTextSize(2);
    ttgo->tft->setTextColor(txt_main_col);
    ttgo->tft->setCursor(5,5);
    ttgo->tft->print(output);
    delay(100);
  }

  if(!M5.BtnA.read()&&M5.BtnB.read()&&!M5.BtnC.read()){
    if(symbol == String("=")) output = calculate(output);
    else output+= symbol;
    symbol = String(symbols[i]);
    ttgo->tft->setCursor(10,120);
    ttgo->tft->setTextSize(5);
    ttgo->tft->setTextColor(txt_unmain_col);
    iii = 0;
    while(iii<i){
      ttgo->tft->print(String(symbols[iii]));
      iii++;
    }
    ttgo->tft->setTextColor(txt_main_col);
    ttgo->tft->print(symbol);
    ttgo->tft->setTextColor(txt_unmain_col);
    iii++;
    while(iii<symbols.length()){
      ttgo->tft->print(String(symbols[iii]));
      iii++;
    }
    ttgo->tft->setTextSize(2);
    ttgo->tft->setTextColor(txt_main_col);
    ttgo->tft->setCursor(5,5);
    ttgo->tft->print(output);
    delay(500);
  }
  if(!M5.BtnA.read()&&M5.BtnB.pressedFor(1000)&&!M5.BtnC.read()){
    output = "";
    i = 0;
    ttgo->tft->setTextSize(2);
    ttgo->tft->setTextColor(txt_main_col);
    ttgo->tft->setCursor(5,5);
    ttgo->tft->fillScreen(back_col);
    ttgo->tft->print(output);
  }
  if(i < 0) i = symbols.length()-1;
  if(i >= symbols.length()) i = 0;
  
  delay(10);
}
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
int justlight = 100;
void settings(){
  ttgo->tft->fillScreen(back_col);
  int seti = 0;
  int setset = 0;
  while(!(M5.BtnA.pressedFor(1000)&&M5.BtnC.pressedFor(1000)&&!M5.BtnB.isPressed())){
    
    M5.update();
  switch(setset){
    case 0:
      ttgo->tft->setCursor(10,10);
      ttgo->tft->setTextSize(5);
      ttgo->tft->setTextColor(txt_main_col);
      ttgo->tft->println("theme");
      if(M5.BtnB.wasPressed()){
        ttgo->tft->fillScreen(back_col);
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
    break;
    case 1:
      ttgo->tft->setCursor(10, 10);
      ttgo->tft->setTextSize(10);
      ttgo->tft->println("Volume:"+String(int(gain*10)));
      

      if(M5.BtnB.wasPressed()){
        gain += 0.1;
        if(gain > 1.01){
          gain = 0.1;
        }
        ttgo->tft->fillScreen(back_col);
      }
      if(M5.BtnA.wasPressed()){
        gain = gain - 0.1;
        if(gain < 0.1){
          gain = 1;
        }
        ttgo->tft->fillScreen(back_col);
      }
    break;
    case 2:
      ttgo->tft->setCursor(10, 10);
      ttgo->tft->setTextSize(5);
      ttgo->tft->setTextColor(txt_main_col);
      ttgo->tft->print("Set time and date");
      if(M5.BtnB.wasPressed()){
        tres();
      }
    break;
    case 3:
      ttgo->tft->setCursor(10, 10);
      ttgo->tft->setTextSize(5);
      ttgo->tft->setTextColor(txt_main_col);
      ttgo->tft->print("GMT");
      if(time_offSet < 0){
         ttgo->tft->print(String(time_offSet));
      }else if(time_offSet > 0){
        ttgo->tft->print("+");
        ttgo->tft->print(String(time_offSet));
      }
      if(M5.BtnB.wasPressed()){
        time_offSet++;
        ttgo->tft->fillScreen(back_col);
      }
      if(M5.BtnA.wasPressed()){
        time_offSet--;
        ttgo->tft->fillScreen(back_col);
      }
    break;
    case 4:
      ttgo->tft->setCursor(10, 10);
      ttgo->tft->setTextSize(5);
      ttgo->tft->setTextColor(txt_main_col);
      ttgo->tft->print("Brightness: ");
      ttgo->tft->print(justlight);
      ttgo->tft->print("%");
      if(M5.BtnB.wasPressed()){
        justlight += 10;
        if(justlight > 100) justlight = 10;
        //ttgo->tft->setBrightness(justlight);
        ttgo->tft->fillScreen(back_col);
      }
    break;
  }
  if(M5.BtnC.wasPressed()){
    setset++;
    ttgo->tft->fillScreen(back_col);
  }
  if(setset>4){
    setset=0;
  }
  delay(100);
}
}
///Settings end/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void timer(){
  
  if(M5.BtnA.wasPressed()&&M5.BtnB.wasPressed()&&!M5.BtnC.wasPressed()&&tmr_i>0){
    tmr_i--; 
    ttgo->tft->fillScreen(back_col);
    }
  if(!M5.BtnA.wasPressed()&&M5.BtnB.wasPressed()&&M5.BtnC.wasPressed()&&tmr_i<2){ 
    tmr_i++; 
    ttgo->tft->fillScreen(back_col);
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
      ttgo->tft->setTextColor(txt_main_col);
      ttgo->tft->fillRect(0,0, 320,50, back_col);
      ttgo->tft->setTextSize(5);
      ttgo->tft->setCursor(0,0);
      ttgo->tft->print(String(floor((s_mill_delta%(1000*60*60*24))/(1000*60*60))).substring(0,String(floor((s_mill_delta%(1000*60*60))/(1000*60))).length()-3)+":"+String(floor(s_mill_delta%(1000*60*60)/(1000*60))).substring(0,String(floor((s_mill_delta%(1000*60*60))/(1000*60))).length()-3)+":"+String(floor((s_mill_delta%(1000*60))/1000)).substring(0,String(floor((s_mill_delta%(1000*60))/1000)).length()-3)+".");
      ttgo->tft->setTextColor(txt_unmain_col);
      ttgo->tft->print(String(floor((s_mill_delta%1000)/10)).substring(0,String(floor((s_mill_delta%1000)/10)).length()-3));
      drawClock(160,150,80, floor((s_mill_delta%(1000*60*60*24))/(1000*60*60)), floor(s_mill_delta%(1000*60*60)/(1000*60)), floor((s_mill_delta%(1000*60))/1000));
      if(!M5.BtnA.wasPressed()&&M5.BtnB.wasPressed()&&!M5.BtnC.wasPressed()){
        scndmr_on = 0;
      }
    }else if(s_mill_delta == 0){
      s_mill_delta = s_mill1-s_mill0;
      ttgo->tft->setTextColor(txt_main_col);
      ttgo->tft->fillRect(0,0, 320,50, back_col);
      ttgo->tft->setTextSize(5);
      ttgo->tft->setCursor(0,0);
      ttgo->tft->print(String(floor(s_mill_delta%(1000*60*60*24)/(1000*60*60))).substring(0,String(floor((s_mill_delta%(1000*60*60))/(1000*60))).length()-3)+":"+String(floor(s_mill_delta%(1000*60*60)/(1000*60))).substring(0,String(floor((s_mill_delta%(1000*60*60))/(1000*60))).length()-3)+":"+String(floor((s_mill_delta%(1000*60))/1000)).substring(0,String(floor((s_mill_delta%(1000*60))/1000)).length()-3)+".");
      ttgo->tft->setTextColor(txt_unmain_col);
      ttgo->tft->print(String(floor((s_mill_delta%1000)/10)).substring(0,String(floor((s_mill_delta%1000)/10)).length()-3));
    }
  }
  //конец секундомера
  //начало таймера
  if(tmr_i == 0){
      ttgo->tft->setTextColor(txt_main_col);
      ttgo->tft->fillRect(0,0, 320,50, back_col);
      ttgo->tft->setTextSize(5);
      ttgo->tft->setCursor(0,0);
      if(M5.BtnA.isPressed()&&!M5.BtnB.wasPressed()&&!M5.BtnC.wasPressed()&&t_d>0&&!tmr_on){
        t_d -=1;
        ttgo->tft->fillScreen(back_col);
      }
      if(!M5.BtnA.wasPressed()&&!M5.BtnB.wasPressed()&&M5.BtnC.isPressed()&&!tmr_on){
        t_d +=1;
        ttgo->tft->fillScreen(back_col);
      }
      if(!tmr_on){
        ttgo->tft->print(String(floor(t_d%3600)/60).substring(0,String(floor(t_d%3600)/60).length()-3)+":"+String(t_d%60)+":00");
        drawClock(160,150,80, floor((t_d%3600)/60), t_d%60, 0);
      }
      if(!tmr_on&&M5.BtnB.pressedFor(1000)&&!M5.BtnA.isPressed()&&!M5.BtnC.isPressed()){
        t_0 = millis();
        t_1 = millis()+t_d*1000*60;
        tmr_on = 1;
      }
      if(tmr_on){
        ttgo->tft->setTextColor(txt_main_col);
        ttgo->tft->fillRect(0,0, 320,50, back_col);
        ttgo->tft->setTextSize(5);
        ttgo->tft->setCursor(0,0);
        t_0 = millis();
        t_d = t_1 - t_0;
        int th = floor((t_d%(1000*60*60*24))/(1000*60*60));
        int tm = floor((t_d%(60*60*1000))/(60*1000));
        int ts = floor((t_d%(60*1000))/1000);
        ttgo->tft->print(String(th)+":"+String(tm)+":"+String(ts));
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
    ttgo->tft->fillRect(100,0, 400,50, back_col);
    ttgo->tft->setTextColor(txt_main_col);
    ttgo->tft->setTextSize(5);
    ttgo->tft->setCursor(100,0);
    ttgo->tft->print(String(int(floor((b_m%(60*24))/60)))+":"+String(b_m%60));
    if(!M5.BtnA.isPressed()&&M5.BtnB.wasPressed()&&!M5.BtnC.isPressed()) {
      if(b_on){
        b_on = 0;
      }else{
      b_on = 1;
      }
    }
    if(b_on){
      ttgo->tft->fillCircle(160,150,16, GREEN);
    }else{
      ttgo->tft->fillCircle(160,150,16, RED);
    }
  }
  //конец будильника
}
///timer end///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///wifi settings
int w_i0 = 0;
int w_i1 = 0;
int w_i2 = 0;
int w_l  = 0;
bool w_ion = false;
int w_pref_was = false;
String w_name[10];
String w_pass[10];

String w_symb = "0123456789aAbBcCdDeEfFgGhHiIjJkKlLmMnNoOpPqQrRsStTuUvVwWxXyYzZ-_";
int w_symb_i = 0;

String text_new = "";
void wifi_s(){
  if(w_pref_was == false){
    preferences.begin("WiFi", false);
    w_name[0] = preferences.getString("name0", "");
    w_pass[0] = preferences.getString("pass0", "");
    w_name[1] = preferences.getString("name1", "");
    w_pass[1] = preferences.getString("pass1", "");
    w_name[2] = preferences.getString("name2", "");
    w_pass[2] = preferences.getString("pass2", "");
    w_name[3] = preferences.getString("name3", "");
    w_pass[3] = preferences.getString("pass3", "");
    w_name[4] = preferences.getString("name4", "");
    w_pass[4] = preferences.getString("pass4", "");
    w_name[5] = preferences.getString("name5", "");
    w_pass[5] = preferences.getString("pass5", "");
    w_name[6] = preferences.getString("name6", "");
    w_pass[6] = preferences.getString("pass6", "");
    w_name[7] = preferences.getString("name7", "");
    w_pass[7] = preferences.getString("pass7", "");
    w_name[8] = preferences.getString("name8", "");
    w_pass[8] = preferences.getString("pass8", "");
    w_name[9] = preferences.getString("name9", "");
    w_pass[9] = preferences.getString("pass9", "");
    preferences.end();
    w_pref_was = true;
  }
  if(w_l == 0){
    //////////////////////////////////////////////////////////
    ttgo->tft->setTextSize(2);
    ttgo->tft->setTextColor(txt_main_col);
    ttgo->tft->setCursor(0,10);
    int w_ii = 0;
    if(w_ion == false){
      ttgo->tft->setTextColor(txt_unmain_col);
      ttgo->tft->setCursor(0, w_i0*20+10);
      ttgo->tft->print(String("->"));
      ttgo->tft->setTextColor(txt_main_col);
      w_ion = true;
      while(w_ii < 10){
        ttgo->tft->print(String("  "));
        ttgo->tft->setCursor(20, w_ii*20+10);
        ttgo->tft->print(String(w_name[w_ii]));
        w_ii++;
      }
      delay(500);
      M5.update();
    }
    
    if(M5.BtnA.wasPressed() && !M5.BtnB.isPressed() && !M5.BtnC.isPressed()){
      w_i0--;
      if(w_i0<0) w_i0 = 9;
      ttgo->tft->fillScreen(back_col);
      ttgo->tft->setTextColor(txt_unmain_col);
      ttgo->tft->setCursor(0, w_i0*20+10);
      ttgo->tft->print(String("->"));
      ttgo->tft->setTextColor(txt_main_col);
      while(w_ii < 10){
        ttgo->tft->print(String("  "));
        ttgo->tft->setCursor(20, w_ii*20+10);
        ttgo->tft->print(String(w_name[w_ii]));
        w_ii++;
      }
    }
    if(!M5.BtnA.isPressed() && !M5.BtnB.isPressed() && M5.BtnC.wasPressed()){
      w_i0++;
      if(w_i0>9) w_i0 = 0;
      ttgo->tft->fillScreen(back_col);
      ttgo->tft->setTextColor(txt_unmain_col);
      ttgo->tft->setCursor(0, w_i0*20+10);
      ttgo->tft->print(String("->"));
      ttgo->tft->setTextColor(txt_main_col);
      while(w_ii < 10){
        ttgo->tft->print(String("  "));
        ttgo->tft->setCursor(20, w_ii*20+10);
        ttgo->tft->print(String(w_name[w_ii]));
        w_ii++;
      }
    }
    if(!M5.BtnA.isPressed() && M5.BtnB.pressedFor(500) && !M5.BtnC.isPressed()){
      if(wifi_r(const_cast<char*>(w_name[w_i0].c_str()),const_cast<char*>(w_pass[w_i0].c_str()))){
        ttgo->tft->setTextColor(txt_unmain_col);
        ttgo->tft->fillScreen(back_col);
        ttgo->tft->setCursor(0,10);
        ttgo->tft->print(String("Connected successfully to ")+String(w_name[w_i0]));
        delay(2000);
        timeClient.begin();
        timeClient.setTimeOffset(time_offSet);
        timeClient.update();
        setTime(timeClient.getEpochTime()+time_offSet*3600);
        timeClient.end();
        w_ion = false;
        ttgo->tft->fillScreen(back_col);
      }else{
        ttgo->tft->setTextColor(txt_main_col);
        ttgo->tft->fillScreen(back_col);
        ttgo->tft->setCursor(0,10);
        ttgo->tft->print("ERROR");
        delay(1000);
        w_ion = false;
        ttgo->tft->fillScreen(back_col);
      }
    }
    if(!M5.BtnA.isPressed() && M5.BtnB.wasPressed() && M5.BtnC.wasPressed()){
      w_l = 1;
      text_new = w_name[w_i0];
    }
    ////////////////////////////////////////////////////////////////
  }else if(w_l == 1){
    ////////////////////////////////////////////////////////////
    ttgo->tft->setTextSize(4);
    ttgo->tft->fillScreen(back_col);
    ttgo->tft->setCursor(0,10);
    ttgo->tft->setTextColor(txt_main_col);
    ttgo->tft->print("SSiD: ");
    ttgo->tft->print(String(text_new));
    ttgo->tft->setCursor(0,200);
    int w_ii = 0;
    while(w_ii < 11){
      if(w_i1>63){ w_i1 = 0;}
      if(w_ii == 5){
        ttgo->tft->setTextColor(txt_unmain_col);
        ttgo->tft->print(String(w_symb[w_i1 + w_ii - 5]));
        ttgo->tft->setTextColor(txt_main_col);
      }else{
        ttgo->tft->print(String(w_symb[w_i1 + w_ii - 5]));
      }
      w_ii++;
    }
    if(w_i1 < 0 ) w_i1 = 64 + w_i1;
    if(M5.BtnA.isPressed() && !M5.BtnB.isPressed() && !M5.BtnC.isPressed()){
      w_i1--;
      if(w_i1<0) w_i1 = 63;
    }
    if(!M5.BtnA.isPressed() && !M5.BtnB.isPressed() && M5.BtnC.isPressed()){
      w_i1++;
      if(w_i1>63) w_i1 = 0;
    }
    if(!M5.BtnA.isPressed() && M5.BtnB.pressedFor(250) && !M5.BtnC.isPressed()){
      text_new += w_symb[w_i1];
      delay(100);
    }
    if(M5.BtnA.wasPressed() && M5.BtnB.wasPressed() && !M5.BtnC.isPressed()){
      int t_ii = 0;
      String t_new = "";
      while(t_ii < text_new.length()-1){
        t_new += text_new[t_ii];
        t_ii++;
      }
      text_new = t_new;
    }
    if(!M5.BtnA.isPressed() && M5.BtnB.wasPressed() && M5.BtnC.wasPressed()){
      w_l = 2;
      w_name[w_i0] = text_new;
      text_new = w_pass[w_i0];
    }
    ///////////////////////////////////////////////////
  }else if(w_l == 2){
    ///////////////////////////////////////////////////
    ttgo->tft->setTextSize(3);
    ttgo->tft->fillScreen(back_col);
    ttgo->tft->setCursor(0,10);
    ttgo->tft->setTextColor(txt_main_col);
    ttgo->tft->print("Password: ");
    ttgo->tft->print(String(text_new));
    ttgo->tft->setCursor(0,200);
    int w_ii = 0;
    ttgo->tft->setTextSize(4);
    while(w_ii < 11){
      if(w_i1>63){ w_i1 = 0;}
      if(w_ii == 5){
        ttgo->tft->setTextColor(txt_unmain_col);
        ttgo->tft->print(String(w_symb[w_i1 + w_ii - 5]));
        ttgo->tft->setTextColor(txt_main_col);
      }else{
        ttgo->tft->print(String(w_symb[w_i1 + w_ii - 5]));
      }
      w_ii++;
    }
    if(w_i1 < 0 ) w_i1 = 64 + w_i1;
    if(M5.BtnA.isPressed() && !M5.BtnB.isPressed() && !M5.BtnC.isPressed()){
      w_i1--;
      if(w_i1<0) w_i1 = 63;
    }
    if(!M5.BtnA.isPressed() && !M5.BtnB.isPressed() && M5.BtnC.isPressed()){
      w_i1++;
      if(w_i1>63) w_i1 = 0;
    }
    if(!M5.BtnA.isPressed() && M5.BtnB.pressedFor(250) && !M5.BtnC.isPressed()){
      text_new += w_symb[w_i1];
      delay(100);
    }
    if(M5.BtnA.wasPressed() && M5.BtnB.wasPressed() && !M5.BtnC.isPressed()){
      int t_ii = 0;
      String t_new = "";
      while(t_ii < text_new.length()-1){
        t_new += text_new[t_ii];
        t_ii++;
      }
      text_new = t_new;
    }
    if(!M5.BtnA.isPressed() && M5.BtnB.wasPressed() && M5.BtnC.wasPressed()){
      w_l = 0;
      w_pass[w_i0] = text_new;
      text_new = "";
      preferences.begin("WiFi", false);
      //preferences.remove(String("name") + String(w_i0));
      //preferences.remove(String("pass") + String(w_i0));
      String qwerty_wname = String("name") + String(w_i0);
      String qwerty_wpass = String("pass") + String(w_i0);
      preferences.putString(qwerty_wname.c_str(), w_name[w_i0].c_str());
      preferences.putString(qwerty_wpass.c_str(), w_pass[w_i0].c_str());
      preferences.end();
      w_ion = false;
    }
    /////////////////////////////////////////////////////////////////////////////////
  }
}
///wifi settings end//////////////////////////////////////////////////////////////////////////////////////////////////
void loop() {
  M5.update();

  if(M5.BtnA.pressedFor(1000)&&M5.BtnC.pressedFor(1000)&&!M5.BtnB.isPressed()){
    if(!mn){
    mn = 1;
    clck = 0;
    tmr = 0;
    wifi_on = 0;
    ttgo->tft->fillScreen(back_col);
    ttgo->tft->fillRect(90-(mni-2)*50, 100, 40, 40, all_col);
    
    ttgo->tft->setTextSize(2);
    ttgo->tft->setTextColor(clock_unmain_col);
    ttgo->tft->setCursor(90-(mni-2)*50,105);
    ttgo->tft->drawString("-",95-(mni-2)*50,105);
    ttgo->tft->drawString("X",112-(mni-2)*50,105);
    ttgo->tft->drawString("+",95-(mni-2)*50,122);
    ttgo->tft->drawString("=",112-(mni-2)*50,122);
    ttgo->tft->drawRect(135, 95, 50, 50, txt_unmain_col);

    ttgo->tft->fillCircle(210-(mni-2)*50,120,16, all_col);
    ttgo->tft->fillCircle(210-(mni-2)*50,120,10, back_col); 
    ttgo->tft->fillTriangle(204-(mni-2)*50,135, 210-(mni-2)*50,140, 216-(mni-2)*50,135, all_col);
    ttgo->tft->fillTriangle(224-(mni-2)*50,126, 224-(mni-2)*50,134, 216-(mni-2)*50,135, all_col);
    ttgo->tft->fillTriangle(224-(mni-2)*50,126, 230-(mni-2)*50,120, 224-(mni-2)*50,114, all_col);
    ttgo->tft->fillTriangle(216-(mni-2)*50,104, 224-(mni-2)*50,106, 224-(mni-2)*50,114, all_col);
    ttgo->tft->fillTriangle(216-(mni-2)*50,104, 210-(mni-2)*50,100, 204-(mni-2)*50,106, all_col);
    ttgo->tft->fillTriangle(196-(mni-2)*50,114, 196-(mni-2)*50,106, 204-(mni-2)*50,106, all_col);
    ttgo->tft->fillTriangle(196-(mni-2)*50,114, 190-(mni-2)*50,120, 196-(mni-2)*50,126, all_col);
    ttgo->tft->fillTriangle(204-(mni-2)*50,135, 196-(mni-2)*50,134, 196-(mni-2)*50,126, all_col);

    ttgo->tft->fillTriangle(240-(mni-2)*50,140, 240-(mni-2)*50,100, 280-(mni-2)*50,120, all_col);

    ttgo->tft->drawCircle(60-(mni-2)*50,120, 20, all_col);
    ttgo->tft->fillTriangle(40-(mni-2)*50,110, 40-(mni-2)*50,100, 50-(mni-2)*50,100, all_col);
    ttgo->tft->fillTriangle(70-(mni-2)*50,100, 80-(mni-2)*50,110, 80-(mni-2)*50,100, all_col);

    ttgo->tft->drawString("WiFi",290-(mni-2)*50,115);
  }
  }
  ///mn clcltr
  if(mn){    
    if(M5.BtnA.wasPressed()){
      mni--;
      if(mni<0){
        mni = 5;
      }
      ttgo->tft->fillScreen(back_col);
      ttgo->tft->fillRect(90-(mni-2)*50, 100, 40, 40, all_col);
    
      ttgo->tft->setTextSize(2);
      ttgo->tft->setTextColor(clock_unmain_col);
      ttgo->tft->setCursor(90-(mni-2)*50,105);
      ttgo->tft->drawString("-",95-(mni-2)*50,105);
      ttgo->tft->drawString("X",112-(mni-2)*50,105);
      ttgo->tft->drawString("+",95-(mni-2)*50,122);
      ttgo->tft->drawString("=",112-(mni-2)*50,122);
      ttgo->tft->drawRect(135, 95, 50, 50, txt_unmain_col);
    
      ttgo->tft->fillCircle(210-(mni-2)*50,120,16, all_col);
      ttgo->tft->fillCircle(210-(mni-2)*50,120,10, back_col); 
      ttgo->tft->fillTriangle(204-(mni-2)*50,135, 210-(mni-2)*50,140, 216-(mni-2)*50,135, all_col);
      ttgo->tft->fillTriangle(224-(mni-2)*50,126, 224-(mni-2)*50,134, 216-(mni-2)*50,135, all_col);
      ttgo->tft->fillTriangle(224-(mni-2)*50,126, 230-(mni-2)*50,120, 224-(mni-2)*50,114, all_col);
      ttgo->tft->fillTriangle(216-(mni-2)*50,104, 224-(mni-2)*50,106, 224-(mni-2)*50,114, all_col);
      ttgo->tft->fillTriangle(216-(mni-2)*50,104, 210-(mni-2)*50,100, 204-(mni-2)*50,106, all_col);
      ttgo->tft->fillTriangle(196-(mni-2)*50,114, 196-(mni-2)*50,106, 204-(mni-2)*50,106, all_col);
      ttgo->tft->fillTriangle(196-(mni-2)*50,114, 190-(mni-2)*50,120, 196-(mni-2)*50,126, all_col);
      ttgo->tft->fillTriangle(204-(mni-2)*50,135, 196-(mni-2)*50,134, 196-(mni-2)*50,126, all_col);

      ttgo->tft->fillTriangle(240-(mni-2)*50,140, 240-(mni-2)*50,100, 280-(mni-2)*50,120, all_col);

      ttgo->tft->drawCircle(60-(mni-2)*50,120, 20, all_col);
      ttgo->tft->fillTriangle(40-(mni-2)*50,110, 40-(mni-2)*50,100, 50-(mni-2)*50,100, all_col);
      ttgo->tft->fillTriangle(70-(mni-2)*50,100, 80-(mni-2)*50,110, 80-(mni-2)*50,100, all_col);

      ttgo->tft->drawString("WiFi",290-(mni-2)*50,115);

      ttgo->tft->drawString("WWW",290-(mni-3)*50,115);
    }
    if(M5.BtnC.wasPressed()){
      mni++;
      if(mni>5){
        mni = 0;
      }
      ttgo->tft->fillScreen(back_col);
      ttgo->tft->fillRect(90-(mni-2)*50, 100, 40, 40, all_col);
    
      ttgo->tft->setTextSize(2);
      ttgo->tft->setTextColor(clock_unmain_col);
      ttgo->tft->setCursor(90-(mni-2)*50,105);
      ttgo->tft->drawString("-",95-(mni-2)*50,105);
      ttgo->tft->drawString("X",112-(mni-2)*50,105);
      ttgo->tft->drawString("+",95-(mni-2)*50,122);
      ttgo->tft->drawString("=",112-(mni-2)*50,122);
      ttgo->tft->drawRect(135, 95, 50, 50, txt_unmain_col);
    
      ttgo->tft->fillCircle(210-(mni-2)*50,120,16, all_col);
      ttgo->tft->fillCircle(210-(mni-2)*50,120,10, back_col); 
      ttgo->tft->fillTriangle(204-(mni-2)*50,135, 210-(mni-2)*50,140, 216-(mni-2)*50,135, all_col);
      ttgo->tft->fillTriangle(224-(mni-2)*50,126, 224-(mni-2)*50,134, 216-(mni-2)*50,135, all_col);
      ttgo->tft->fillTriangle(224-(mni-2)*50,126, 230-(mni-2)*50,120, 224-(mni-2)*50,114, all_col);
      ttgo->tft->fillTriangle(216-(mni-2)*50,104, 224-(mni-2)*50,106, 224-(mni-2)*50,114, all_col);
      ttgo->tft->fillTriangle(216-(mni-2)*50,104, 210-(mni-2)*50,100, 204-(mni-2)*50,106, all_col);
      ttgo->tft->fillTriangle(196-(mni-2)*50,114, 196-(mni-2)*50,106, 204-(mni-2)*50,106, all_col);
      ttgo->tft->fillTriangle(196-(mni-2)*50,114, 190-(mni-2)*50,120, 196-(mni-2)*50,126, all_col);
      ttgo->tft->fillTriangle(204-(mni-2)*50,135, 196-(mni-2)*50,134, 196-(mni-2)*50,126, all_col);

      ttgo->tft->fillTriangle(240-(mni-2)*50,140, 240-(mni-2)*50,100, 280-(mni-2)*50,120, all_col);

      ttgo->tft->drawCircle(60-(mni-2)*50,120, 20, all_col);
      ttgo->tft->fillTriangle(40-(mni-2)*50,110, 40-(mni-2)*50,100, 50-(mni-2)*50,100, all_col);
      ttgo->tft->fillTriangle(70-(mni-2)*50,100, 80-(mni-2)*50,110, 80-(mni-2)*50,100, all_col);

      ttgo->tft->drawString("WiFi",290-(mni-2)*50,115);
    }
    
  }

  if(M5.BtnB.wasPressed()){
    ttgo->tft->fillScreen(back_col);
    mn = 0;
    switch(mni){
      case 0: tmr = 1; break;
      case 1: calc(); break;
      case 2: clck = 1; break;
      case 3: settings(); break;
      case 4: break;
      case 5: wifi_on = 1; w_ion = false; break;
    }
  }
    //ending
  if(tmr) timer();
  if(tmr_on){
    if(millis()>t_1){
      while(!M5.BtnB.wasPressed()){
        M5.Speaker.tone();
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
  if(wifi_on) wifi_s();
  
  if(b_on && b_m == minute()){
    while(!M5.BtnB.wasPressed()){
        M5.Speaker.tone();
        delay(100);
        M5.Speaker.mute();
        delay(100);
        M5.update();
      }
      M5.Speaker.mute();
      b_on = 0;
  }
  
  cr();
  
  if(!scndmr_on)delay(145);
}
////END////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
