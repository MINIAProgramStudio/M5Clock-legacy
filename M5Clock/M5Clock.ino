#include <M5Stack.h>
int cst = 50;
int clcltr = 0;
int clck = 1;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int c_x = 295;
int c_y = 215;
int c_r = 20;
int rc;
float pi = 3.1415;
int mm = 0;
int m1 = 0;
int hh = 0;
int ss = 0;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
float h = 0;
float m = 0;
float s = 0;

String symbols = "=12345.67890=*/+-^>";
String symbol;
String output;
int i = 0;
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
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
String calc(String zzz)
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
//calc///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////






void setup() {
  M5.begin();
  M5.Power.begin();
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setTextColor(GREEN);
}








//setup//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void pr(){
  symbol = String(symbols[i]);
  M5.Lcd.fillRect(0, 0, 220, 240, BLACK);
  M5.Lcd.fillRect(0, 0, 340, 140, BLACK);
  M5.Lcd.setTextSize(5);
  M5.Lcd.setCursor(150,150);
  M5.Lcd.print(symbol);
  M5.Lcd.setCursor(50,50);
  M5.Lcd.setTextSize(2);
  if(output.length() > 50) output = String("Error:too much symbols");
  M5.Lcd.print(output);
}
//pr///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void cr(){
  ///setup
  s = ((millis()-ss) % (1000*60))/1000;
  m = (((millis()-mm) % (1000*60*60))/(1000*60));
  h = (((millis()-hh) % (1000*60*60*12))/(1000*60*60));
  if(s<6||rc){
    rc = 0;
  if(h >= floor(h)&&h <= (floor(h) + 0.0164)) h = floor(h);
  ///setupend
  M5.Lcd.fillRect(c_x-c_r, c_y-c_r, c_r*2, c_r*2, BLACK);
  M5.Lcd.drawCircle(c_x, c_y, c_r, WHITE);
  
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
  M5.Lcd.drawLine(hx1, hy1, hx2, hy2, WHITE);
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
  M5.Lcd.drawLine(mx1, my1, mx2, my2, WHITE);
  ///minutes
  /*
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
  M5.Lcd.drawLine(sx1, sy1, sx2, sy2, RED);*/
  ///seconds
  int ii = 0;
  while(ii<12){
  float d_a = (ii * pi / 6);
  int d_y = -floor(c_r * cos(d_a));
  int d_x = floor(c_r * sin(d_a));
  int dx, dy;
    dx = d_x + c_x;
    dy = d_y + c_y;
  M5.Lcd.fillCircle(dx, dy, 3, WHITE);
  ii++;
  }
  //////////////////////////////////////////////////////
  M5.Lcd.fillCircle(c_x, c_y, floor(c_r / 10), RED);
}
}
//cr/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////








void loop() {
  delay(10);
  M5.update();
  //calculator//////////////////////
  symbol = String(symbols[i]);
  if(clcltr){
    
  
  if(M5.BtnA.wasPressed()&&!M5.BtnB.read()&&!M5.BtnC.read()){
    i--;
    if(i < 0) i = symbols.length()-1;
    if(i >= symbols.length()) i = 0;
    symbol = String(symbols[i]);
    pr();
  }

  if(!M5.BtnA.read()&&!M5.BtnB.read()&&M5.BtnC.wasPressed()){
    i++;
    if(i < 0) i = symbols.length()-1;
    if(i >= symbols.length()) i = 0;
    symbol = String(symbols[i]);
    pr();
  }

  if(!M5.BtnA.read()&&M5.BtnB.pressedFor(250)&&!M5.BtnC.read()&&clcltr){
    if(symbol == String("=")) output = calc(output);
    else if(symbol == String("<")) output = output.substring(0,(output.length()-2));
    else if(symbol != String("=")) output+= symbol;
    cr();
    pr();
  }
  if(!M5.BtnA.read()&&M5.BtnB.pressedFor(1000)&&!M5.BtnC.read()&&clcltr){
    output = "";
    i = 0;
    symbol = String(symbols[i]);
    pr();
  }
  if(i < 0) i = symbols.length()-1;
  if(i >= symbols.length()) i = 0;
  
  }
  //calculator end//////////////////
  if(M5.BtnA.pressedFor(1000)&&M5.BtnC.pressedFor(1000)&&!M5.BtnB.read()){
    if(clck){
      clck = 0;
      clcltr = 1;
      M5.Lcd.fillScreen(BLACK);
      pr();
      rc = 1;
      delay(500);
    }else{
      clck = 1;
      clcltr = 0;
      M5.Lcd.fillScreen(BLACK);
      rc = 1;
      delay(500);
    }
    
    //loop end//////////////////////////////////////////////
  }
    //clock///////////////////////////
  if(clck){
    c_r = 115;
    c_x = 160;
    c_y = 120;
    cr();
    if(M5.BtnA.pressedFor(500)&&M5.BtnB.pressedFor(500)&&!M5.BtnC.read()){
      mm -= 1000*60*60;
      hh -= 1000*60*60;
      ss = millis();
      cr();
    }
    if(M5.BtnB.pressedFor(500)&&M5.BtnC.pressedFor(500)&&!M5.BtnA.read()){
      mm -= 1000*60;
      hh -= 1000*60;
      ss = millis();
      cr();
    }
    if(M5.BtnA.pressedFor(1000)&&M5.BtnB.pressedFor(1000)&&M5.BtnC.pressedFor(1000)){
      hh = 0;
      mm = 0;
      ss = 0;
    }
  }else{
    c_r = 20;
    c_x = 295;
    c_y = 215;
    cr();
  }
  //clock end/////////////////////////////////////////////
  if(clck)delay(millis()%2000);
  else  delay(millis()%250);
  cr();
}
