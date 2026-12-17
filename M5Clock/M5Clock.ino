#include <M5Stack.h>
String symbols = "aAbBcCdDeEfFgGhHiIjJkKlLmMnNoOpPqQrRsStTuUvVwWxXyYzZ1234567890+-*/.,_<>^=";
String symbol;
String output;
int i = 0;
int h = 7;
int m = 0;
int s = 0;
int si;
int b = 1;
/////////////////////////////////////
bool findSign(String zzz, String sign, String &a, String &b){
  int pos = zzz.indexOf(sign);
  if (pos < 0) return false;
  a = zzz.substring(0,pos);
  b = zzz.substring(pos+1);
  return true;
}//findSign
/////////////////////////////////////
#define S_NO_SIGN -1
#define S_MULT  0
#define S_DIV   1
#define S_PLUS  2
#define S_MINUS 3 
#define S_POW   4

#define S_MAX_NUM 5
String signs[S_MAX_NUM] = {"*", "/", "+", "-", "^"};
////////////////////////////////////
String calc(String zzz)
{
  String a = ""; String b = "";
  float aa, bb, res;
  int s = S_NO_SIGN;
  for (int i=0; i<S_MAX_NUM; i++)
    if (findSign(zzz,signs[i], a, b))
     {
      s = i;
      aa = a.toFloat();
      bb = b.toFloat();
     }
switch (s) 
{
  case S_MULT: return String (aa*bb);
  case S_DIV:  if (bb!=0) return String (aa/bb); else return "Error: Div 0";
  case S_PLUS: return String(aa+bb);
  case S_MINUS: return String(aa-bb);
  case S_POW: return String(pow(aa,bb));
  case S_NO_SIGN: 
  default:
  return "Error: Operation";
}
}

////////////////////////////////////
void setup() {
  M5.begin();
  M5.Power.begin();
  M5.Lcd.setBrightness(1000);
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setTextSize(5);
  M5.Lcd.setCursor(140,200);
  M5.Lcd.setTextColor(GREEN);
  symbol=symbols[i];
  M5.Lcd.print(symbol);
  M5.Lcd.setCursor(190,210);
  M5.Lcd.setTextSize(3);
  M5.Lcd.print(String(h)+":"+String(m));
  }
/////////////////////
/////////////////////////////
void lr(){
  M5.Lcd.fillScreen(BLACK); 
  M5.Lcd.setTextColor(GREEN);
  if(b){
    M5.Lcd.setCursor(210,210);
    M5.Lcd.setTextSize(3);
    M5.Lcd.print(String(h)+":"+String(m));
  }else{
    M5.Lcd.setCursor(100,100);
    M5.Lcd.setTextSize(20);
    M5.Lcd.print(String(h)+":"+String(m));
  }
  
  if(b){
  M5.Lcd.setTextSize(5);
  M5.Lcd.setCursor(140,200);
  M5.Lcd.print(symbol);
  M5.Lcd.setCursor(10,10);
  M5.Lcd.setTextSize(2);
  M5.Lcd.print(output);
  }
  if(!b){
    M5.Lcd.setCursor(10,200);
    M5.Lcd.setTextColor(RED);
    M5.Lcd.setTextSize(3);
    M5.Lcd.print("LOCKED");
  }
}
/////////////////////
void loop(){
  M5.update();
  if(b){
  if(M5.BtnC.read()&&!M5.BtnB.read()&&!M5.BtnA.read()){
    i++;
    if(i>symbols.length()-1){
      i=0;
    }
    symbol=symbols[i];
    lr();
  }
  if(M5.BtnA.read()&&!M5.BtnB.read()&&!M5.BtnC.read()){
    i--;
    if(i<0){
      i=symbols.length()-1;
    }
    symbol=symbols[i];
    lr();
  }
  if(M5.BtnB.wasPressed()&&!M5.BtnA.read()&&!M5.BtnC.read()){
    symbol=symbols[i];
    if(String(symbol)==String("<")) symbol = "\n";
    if(String(symbol)!=String("="))output+=symbol;
    if(String(symbol)==String("=")){
     output = calc(output);
    }
   lr();
    
  }
  if(M5.BtnB.pressedFor(1000)&&!M5.BtnC.read()&&!M5.BtnA.read()){
    output="";
    i=0;
    symbol=symbols[i];
    lr();
  }
  
    

    
  
  }
  if(si==5||si==0){
  delay(97);
  }else{
    delay(100);
  }
  si++;
  if(si>9){
    if(M5.BtnA.pressedFor(500)&&M5.BtnC.pressedFor(500)){
    if(b){
      b=0;
      //M5.Lcd.setBrightness(10);
      lr();
    }else{
      //M5.Lcd.setBrightness(100);
      b=1;
      lr();
    }
    }
    si=0; 
    s++; 
    if(!b) lr();
    if(M5.BtnA.read()&&M5.BtnB.pressedFor(200)&&!M5.BtnC.read()&&b){
    h++;
    lr();
  }
  if(!M5.BtnA.read()&&M5.BtnB.pressedFor(200)&&M5.BtnC.read()&&b){
    m++;
    lr();
  }
  
  }
  if(s>59){
    s=0;
    m++;
    
    lr();
  }
  if(m>59){
    m=0;
    h++;
  }
  if(h>23){
    h=0;
  }
}
