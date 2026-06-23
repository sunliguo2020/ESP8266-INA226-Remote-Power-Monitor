/* *****************************************************************
 *
 * Download latest Blinker library here:
 * https://github.com/blinker-iot/blinker-library/archive/master.zip
 * 
 * 
 * Blinker is a cross-hardware, cross-platform solution for the IoT. 
 * It provides APP, device and server support, 
 * and uses public cloud services for data transmission and storage.
 * It can be used in smart home, data monitoring and other fields 
 * to help users build Internet of Things projects better and faster.
 * 
 * Make sure installed 2.5.0 or later ESP8266/Arduino package,
 * if use ESP8266 with Blinker.
 * https://github.com/esp8266/Arduino/releases
 * 
 * Make sure installed 1.0.2 or later ESP32/Arduino package,
 * if use ESP32 with Blinker.
 * https://github.com/espressif/arduino-esp32/releases
 * 
 * Docs: https://doc.blinker.app/
 *       https://github.com/blinker-iot/blinker-doc/wiki
 * 
 * *****************************************************************
 * 
 * Blinker 库下载地址:
 * https://github.com/blinker-iot/blinker-library/archive/master.zip
 * 
 * Blinker 是一套跨硬件、跨平台的物联网解决方案，提供APP端、设备端、
 * 服务器端支持，使用公有云服务进行数据传输存储。可用于智能家居、
 * 数据监测等领域，可以帮助用户更好更快地搭建物联网项目。
 * 
 * 如果使用 ESP8266 接入 Blinker,
 * 请确保安装了 2.5.0 或更新的 ESP8266/Arduino 支持包。
 * https://github.com/esp8266/Arduino/releases
 * 
 * 如果使用 ESP32 接入 Blinker,
 * 请确保安装了 1.0.2 或更新的 ESP32/Arduino 支持包。
 * https://github.com/espressif/arduino-esp32/releases
 * 
 * 文档: https://doc.blinker.app/
 *       https://github.com/blinker-iot/blinker-doc/wiki
 * 
 * *****************************************************************/

#define BLINKER_WIFI
#define BLINKER_ALIGENIE_SENSOR
#define BLINKER_ALIGENIE_PRINT Serial
#define BLINKER_MIOT_LIGHT   //定义为语音控制灯设备
//#define BLINKER_WITH_SSL
#include <Blinker.h>
#include <DHT.h>
#include <WiFiUdp.h>
char auth[] = "bilingker密匙";
char ssid[] = "无线名称";
char pswd[] = "无线密码";

#define Number_1 "BusVoltage"
#define Number_2 "ShuntCurrent"
#define Number_3 "BusPower"
#define Number_4 "CapaPower"
#define Number_5 "BlinkerTime"
#define Number_9 "Da"
#define Number_8 "BusPower1"

unsigned int Rs = 220000;//R1取值为220k  NTC测温
double Vcc = 3.3;
int val = 0;
double V_NTC;
double R_NTC;

//定义按键采样为D8
int touchPin = D8;
// 模式0：亮/灭   模式1： 常亮/闪烁
//bool isshow = false;
// 按键按下去的时间     按键按起来的时间    第一次按按键的时间
long touchDownTime = 0, touchUpTime = 0, firstTouchTime = 0;
// 是否单击   是否双击
bool isOne = 0, isDouble = 0;
// 按键状态 0：无任何操作，1：单机  2: 双击   3：长按
int touchStatus = 0;

static unsigned long time1 = millis();
static unsigned long time3 = millis();
static unsigned long time7 = millis();
static unsigned long time8 = millis();
static unsigned long time2 = 0, time4 = 0;
static unsigned long time5 = 0, time6 = 0,time9 = 0;


BlinkerNumber Number1(Number_1);
BlinkerNumber Number2(Number_2);
BlinkerNumber Number3(Number_3);
BlinkerNumber Number4(Number_4);
BlinkerNumber Number5(Number_5);
BlinkerNumber Number9(Number_9);
BlinkerNumber Number8(Number_8);
BlinkerNumber DATAA("DATAgl");
//BlinkerNumber DATAB("DATAdl");
BlinkerNumber DATDC("DATAtemp1");
BlinkerNumber TA("ta");
BlinkerNumber FULL("full");
BlinkerText TEXT1("tex-s"); 
BlinkerText TEXT2("tex-s1");
BlinkerText TEXT3("tex-s2");
BlinkerText TEXT4("tex-s4");
// 新建组件对象
//BlinkerButton Button1("btn-1fg");//组件对象,要和APP组件中的“数据键名”一致
BlinkerButton Button2("btn-2fg");
BlinkerButton Button3("btn-3fg");
BlinkerButton Button6("btn-clean");
BlinkerButton Button5("btn-5fg");
BlinkerButton Button4("btn-4fg");
///读取DHTXX传感器相关定义和变量//
BlinkerNumber TEM("tem-1");//设备温度键名


/*****************/
#include <Arduino.h>
#include <INA226.h>

#include <U8g2lib.h>

#ifdef U8X8_HAVE_HW_SPI
#include <SPI.h>
#endif
#ifdef U8X8_HAVE_HW_I2C
#include <Wire.h>
#endif
 const int IA=D5;
 //int buttonState=0;//存储按键值状态

    float BusVoltage ;
    float ShuntCurrent ;
    float BusPower ;
    float CapaPower ;
    float Da ;
    float Sa ;
    float BusPower1;
    float BusPower2;
    float ShuntCurrent1;
    float ta;
    float tem11;
    int Mode=0;
    int Mode1=0;
    int Mode2=0;
    int Displaymode=0;
    int rt;
    int r,e,f,s;
    int BUS_Int;
    int Wendu=0;
    
U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0, /* clock=*/ 2, /* data=*/ 0, /* reset=*/ U8X8_PIN_NONE);
INA226 ina;

const unsigned char Image0[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0x02,0x00,0x02,0x02,0x00,0x02,0x03,0x00,0x02,0x03,0x00,0x02,0x03,0x00,0x02,
0x03,0x00,0x02,0x02,0x00,0x02,0x02,0x00,0x02,0xFE,0xFF,0x03
};//电量为零
const unsigned char Image1[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0x02,0x00,0x03,0x02,0x00,0x03,0x03,0x00,0x03,0x03,0x00,0x03,0x03,0x00,0x03,
0x03,0x00,0x03,0x02,0x00,0x03,0x02,0x00,0x03,0xFE,0xFF,0x03
};//电量为1
const unsigned char Image2[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0x02,0x80,0x03,0x02,0x80,0x03,0x03,0x80,0x03,0x03,0x80,0x03,0x03,0x80,0x03,
0x03,0x80,0x03,0x02,0x80,0x03,0x02,0x80,0x03,0xFE,0xFF,0x03
};//电量为2
const unsigned char Image3[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0x02,0xC0,0x03,0x02,0xC0,0x03,0x03,0xC0,0x03,0x03,0xC0,0x03,0x03,0xC0,0x03,
0x03,0xC0,0x03,0x02,0xC0,0x03,0x02,0xC0,0x03,0xFE,0xFF,0x03
};//电量为3
const unsigned char Image4[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0x02,0xE0,0x03,0x02,0xE0,0x03,0x03,0xE0,0x03,0x03,0xE0,0x03,0x03,0xE0,0x03,
0x03,0xE0,0x03,0x02,0xE0,0x03,0x02,0xE0,0x03,0xFE,0xFF,0x03
};//电量为4
const unsigned char Image5[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0x02,0xF0,0x03,0x02,0xF0,0x03,0x03,0xF0,0x03,0x03,0xF0,0x03,0x03,0xF0,0x03,
0x03,0xF0,0x03,0x02,0xF0,0x03,0x02,0xF0,0x03,0xFE,0xFF,0x03
};//电量为5
const unsigned char Image6[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0x02,0xF8,0x03,0x02,0xF8,0x03,0x03,0xF8,0x03,0x03,0xF8,0x03,0x03,0xF8,0x03,
0x03,0xF8,0x03,0x02,0xF8,0x03,0x02,0xF8,0x03,0xFE,0xFF,0x03
};//电量为6
const unsigned char Image7[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0x02,0xFC,0x03,0x02,0xFC,0x03,0x03,0xFC,0x03,0x03,0xFC,0x03,0x03,0xFC,0x03,
0x03,0xFC,0x03,0x02,0xFC,0x03,0x02,0xFC,0x03,0xFE,0xFF,0x03
};//电量为7
const unsigned char Image8[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0x02,0xFE,0x03,0x02,0xFE,0x03,0x03,0xFE,0x03,0x03,0xFE,0x03,0x03,0xFE,0x03,
0x03,0xFE,0x03,0x02,0xFE,0x03,0x02,0xFE,0x03,0xFE,0xFF,0x03
};//电量为8
const unsigned char Image9[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0x02,0xFF,0x03,0x02,0xFF,0x03,0x03,0xFF,0x03,0x03,0xFF,0x03,0x03,0xFF,0x03,
0x03,0xFF,0x03,0x02,0xFF,0x03,0x02,0xFF,0x03,0xFE,0xFF,0x03
};//电量为9
const unsigned char Image10[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0x82,0xFF,0x03,0x82,0xFF,0x03,0x83,0xFF,0x03,0x83,0xFF,0x03,0x83,0xFF,0x03,
0x83,0xFF,0x03,0x82,0xFF,0x03,0x82,0xFF,0x03,0xFE,0xFF,0x03
};//电量为10
const unsigned char Image11[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0xC2,0xFF,0x03,0xC2,0xFF,0x03,0xC3,0xFF,0x03,0xC3,0xFF,0x03,0xC3,0xFF,0x03,
0xC3,0xFF,0x03,0xC2,0xFF,0x03,0xC2,0xFF,0x03,0xFE,0xFF,0x03
};//电量为11
const unsigned char Image12[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0xE2,0xFF,0x03,0xE2,0xFF,0x03,0xE3,0xFF,0x03,0xE3,0xFF,0x03,0xE3,0xFF,0x03,
0xE3,0xFF,0x03,0xE2,0xFF,0x03,0xE2,0xFF,0x03,0xFE,0xFF,0x03
};//电量为12
const unsigned char Image13[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0xF2,0xFF,0x03,0xF2,0xFF,0x03,0xF3,0xFF,0x03,0xF3,0xFF,0x03,0xF3,0xFF,0x03,
0xF3,0xFF,0x03,0xF2,0xFF,0x03,0xF2,0xFF,0x03,0xFE,0xFF,0x03
};//电量为13
const unsigned char Image14[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0xFA,0xFF,0x03,0xFA,0xFF,0x03,0xFB,0xFF,0x03,0xFB,0xFF,0x03,0xFB,0xFF,0x03,
0xFB,0xFF,0x03,0xFA,0xFF,0x03,0xFA,0xFF,0x03,0xFE,0xFF,0x03
};//电量为14
const unsigned char Image15[]U8X8_PROGMEM = {
0xFE,0xFF,0x03,0xFE,0xFF,0x03,0xFE,0xFF,0x03,0xFF,0xFF,0x03,0xFF,0xFF,0x03,0xFF,0xFF,0x03,
0xFF,0xFF,0x03,0xFE,0xFF,0x03,0xFE,0xFF,0x03,0xFE,0xFF,0x03
};//电量为15

/*const unsigned char Image0[]U8X8_PROGMEM = {
0x00,0x08,0x00,0x00,0x0C,0x00,0xFE,0xFF,0x03,0x02,0x09,0x02,0x83,0x08,0x02,0x43,0x78,0x02,
0xE3,0x21,0x02,0x03,0x11,0x02,0x02,0x09,0x02,0xFE,0xFF,0x03,0x00,0x03,0x00,0x00,0x01,0x00

};//充电图标（空心）*/

const unsigned char Imagecharge[]U8X8_PROGMEM = {
0x00,0x08,0x00,0x00,0x0C,0x00,0xFE,0xFF,0x03,0x02,0x0F,0x02,0x83,0x0F,0x02,0xC3,0x7F,0x02,
0xE3,0x3F,0x02,0x03,0x1F,0x02,0x02,0x0F,0x02,0xFE,0xFF,0x03,0x00,0x03,0x00,0x00,0x01,0x00
};//充电图标（实心）

void button3_callback(const String & state3)//手自动模式（打开手动，关闭自动）
{
    BLINKER_LOG("get button state: ", state3);//APP中的Monitor控件打印的信息
    if (state3=="on") 
    {
        //digitalWrite(D4, LOW);
         Mode=1;
        analogWrite(IA,255);
        TEXT3.print("风扇手动打开");
        Button3.print("on");// 反馈开关状态
       
    } else if(state3=="off"){
     
        //analogWrite(IA,0);
        Mode=0;
        TEXT3.print("风扇自动模式打开");
        Button3.print("off"); // 反馈开关状态
    }
}

void button2_callback(const String & state2)
{
    BLINKER_LOG("get button state: ", state2);//APP中的Monitor控件打印的信息
    if (state2=="on") 
    {   Mode1=1;
        digitalWrite(D6, LOW);///关闭输出
        // 反馈开关状态
        TEXT2.color("#FF0000");
        TEXT2.icon("fad fa-siren-on");
        TEXT2.print("手动关闭(大)");
        Button2.print("on");
    } else if(state2=="off"){
        Mode1=0;
        //digitalWrite(LED_BUILTIN, HIGH);///自动模式输出
        // 反馈开关状态
        TEXT2.print("自动模式1");
        Button2.print("off");
    }
}

void button5_callback(const String & state5)
{
    BLINKER_LOG("get button state: ", state5);//APP中的Monitor控件打印的信息
    if (state5=="on") 
    {   Mode2=1;
        digitalWrite(D7, LOW);///关闭输出
        // 反馈开关状态
        TEXT4.color("#FF0000");
        TEXT4.icon("fad fa-siren-on");
        TEXT4.print("手动关闭(小)");
        Button5.print("on");
    } else if(state5=="off"){
        Mode2=0;
        //digitalWrite(LED_BUILTIN, HIGH);///自动模式输出
        // 反馈开关状态
        TEXT4.print("自动模式2");
        Button5.print("off");
    }
}


void button6_callback(const String & state6)//  电量、峰值功率数据清空
{
    //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    BLINKER_LOG("get button state: ", state6);

    if (state6 == "tap") {
        BLINKER_LOG("Button tap!");

        BusPower1=0;
        Da=0;
        CapaPower=0;
        ShuntCurrent1=0;
        Button6.text("清除成功");
        TEXT3.color("#7CFC00");
        TEXT3.icon("fad fa-siren-on");
        TEXT3.print("清除数据成功");
    }
    
}
void button4_callback(const String & state4)//手自动模式（打开手动，关闭自动）
{
    BLINKER_LOG("get button state: ", state4);//APP中的Monitor控件打印的信息
    if (state4=="on") 
    {   
        Displaymode=1;
        u8g2.clearBuffer();
        u8g2.sendBuffer(); 
        TEXT3.print("屏幕关闭");
        Button4.print("on");// 反馈开关状态
       
    } else if(state4=="off"){
     
        Displaymode=0;
        TEXT3.print("屏幕打开");
        Button4.print("off"); // 反馈开关状态
    }
}


//小爱电源类回调
void miotPowerState(const String & state2)
{
    BLINKER_LOG("need set power state: ", state2);

    if (state2 == BLINKER_CMD_ON) {
       Mode1=1;
        digitalWrite(D6, LOW);///关闭输出
        //digitalWrite(D1, HIGH);       
        BlinkerMIOT.powerState("on");
        BlinkerMIOT.print();
    }
    else if (state2 == BLINKER_CMD_OFF) {
      Mode1=0;
        //digitalWrite(D1, LOW);
        BlinkerMIOT.powerState("off");
        BlinkerMIOT.print();
    }
}

void powerMode()
{
  // 单击判断逻辑
  if (isOne && millis() - firstTouchTime > 150)
  {
    isDouble = 0;
    isOne = 0;
    touchStatus = 1;
  }
  if (touchStatus == 1)
  {
   Displaymode = (Displaymode == 0) ? 1 : 0;
   u8g2.clearBuffer();
   u8g2.sendBuffer(); 
  }
  else if (touchStatus == 2)
  { 
    Displaymode = (Displaymode == 0) ? 1 : 0;
    u8g2.clearBuffer();
    u8g2.sendBuffer(); 
  }
  // 如果是长按，且按下到按起时间超过五秒，则重启系统
  else if (touchStatus == 3 && (touchUpTime - touchDownTime) >= 1000)
  { 

 ESP.restart();
    
  }
  // 重置按键状态
  touchStatus = 0;
}




void checkConfig()
{
  Serial.print("Mode:                  ");
  switch (ina.getMode())
  {
    case INA226_MODE_POWER_DOWN:      Serial.println("Power-Down"); break;
    case INA226_MODE_SHUNT_TRIG:      Serial.println("Shunt Voltage, Triggered"); break;
    case INA226_MODE_BUS_TRIG:        Serial.println("Bus Voltage, Triggered"); break;
    case INA226_MODE_SHUNT_BUS_TRIG:  Serial.println("Shunt and Bus, Triggered"); break;
    case INA226_MODE_ADC_OFF:         Serial.println("ADC Off"); break;
    case INA226_MODE_SHUNT_CONT:      Serial.println("Shunt Voltage, Continuous"); break;
    case INA226_MODE_BUS_CONT:        Serial.println("Bus Voltage, Continuous"); break;
    case INA226_MODE_SHUNT_BUS_CONT:  Serial.println("Shunt and Bus, Continuous"); break;
    default: Serial.println("unknown");
  }

  Serial.print("Samples average:       ");
  switch (ina.getAverages())
  {
    case INA226_AVERAGES_1:           Serial.println("1 sample"); break;
    case INA226_AVERAGES_4:           Serial.println("4 samples"); break;
    case INA226_AVERAGES_16:          Serial.println("16 samples"); break;
    case INA226_AVERAGES_64:          Serial.println("64 samples"); break;
    case INA226_AVERAGES_128:         Serial.println("128 samples"); break;
    case INA226_AVERAGES_256:         Serial.println("256 samples"); break;
    case INA226_AVERAGES_512:         Serial.println("512 samples"); break;
    case INA226_AVERAGES_1024:        Serial.println("1024 samples"); break;
    default: Serial.println("unknown");
  }

  Serial.print("Bus conversion time:   ");
  switch (ina.getBusConversionTime())
  {
    case INA226_BUS_CONV_TIME_140US:  Serial.println("140uS"); break;
    case INA226_BUS_CONV_TIME_204US:  Serial.println("204uS"); break;
    case INA226_BUS_CONV_TIME_332US:  Serial.println("332uS"); break;
    case INA226_BUS_CONV_TIME_588US:  Serial.println("558uS"); break;
    case INA226_BUS_CONV_TIME_1100US: Serial.println("1.100ms"); break;
    case INA226_BUS_CONV_TIME_2116US: Serial.println("2.116ms"); break;
    case INA226_BUS_CONV_TIME_4156US: Serial.println("4.156ms"); break;
    case INA226_BUS_CONV_TIME_8244US: Serial.println("8.244ms"); break;
    default: Serial.println("unknown");
  }

  Serial.print("Shunt conversion time: ");
  switch (ina.getShuntConversionTime())
  {
    case INA226_SHUNT_CONV_TIME_140US:  Serial.println("140uS"); break;
    case INA226_SHUNT_CONV_TIME_204US:  Serial.println("204uS"); break;
    case INA226_SHUNT_CONV_TIME_332US:  Serial.println("332uS"); break;
    case INA226_SHUNT_CONV_TIME_588US:  Serial.println("558uS"); break;
    case INA226_SHUNT_CONV_TIME_1100US: Serial.println("1.100ms"); break;
    case INA226_SHUNT_CONV_TIME_2116US: Serial.println("2.116ms"); break;
    case INA226_SHUNT_CONV_TIME_4156US: Serial.println("4.156ms"); break;
    case INA226_SHUNT_CONV_TIME_8244US: Serial.println("8.244ms"); break;
    default: Serial.println("unknown");
  }

  Serial.print("Max possible current:  ");
  Serial.print(ina.getMaxPossibleCurrent());
  Serial.println(" A");

  Serial.print("Max current:           ");
  Serial.print(ina.getMaxCurrent());
  Serial.println(" A");

  Serial.print("Max shunt voltage:     ");
  Serial.print(ina.getMaxShuntVoltage());
  Serial.println(" V");

  Serial.print("Max power:             ");
  Serial.print(ina.getMaxPower());
  Serial.println(" W");


}



/*****************/


void heartbeat()
{
 //DL.print(ShuntCurrent);
 //GL.print(BusPower);
 TEXT1.icon("fas fa-alarm-clock");
 TEXT1.print(rts());

}

void dataStorage()
{
  Blinker.dataStorage("DATAgl",BusPower);
  //Blinker.dataStorage("DATAdl",ShuntCurrent);
  Blinker.dataStorage("DATAtemp1",Wendu);
 
}

/*****************/

void dataRead(const String & data)
{
    BLINKER_LOG("Blinker readString: ", data);

    Blinker.vibrate();

    uint32_t BlinkerTime = millis();
    
    
    //Blinker.print("V", BusVoltage);
    Number1.icon("fad fa-car-battery");
    Number1.print(BusVoltage);

    //Blinker.print("A", ShuntCurrent);

  

   if(ShuntCurrent>=0)
    {
      Number2.color("#00FF7F");
      Number2.icon("fas fa-battery-bolt");
      Number2.print(ShuntCurrent*1000);
      Number3.print(BusPower);
    }else
    {
    Number2.color("#FF0000");
    Number2.icon("fal fa-battery-half");
    Number2.print(ShuntCurrent*1000);
    Number3.color("#FF0000");
    Number3.print(BusPower);
    }
    



    //Blinker.print("W", BusPower);


    //Blinker.print("mAh", CapaPower);
    
  if(CapaPower<=12000)
  {
    if(CapaPower<=12000&&CapaPower>=8000)
    {
      Number4.color("#FFA500");
      Number4.print(CapaPower);
    }
    if(CapaPower<8000)
    {
      Number4.color("#FF0000");
      Number4.print(CapaPower);
    }
    }else
    {
      Number4.print(CapaPower);
      }
    


    //Blinker.print("millis", BlinkerTime);
    //Number5.print(BlinkerTime/1000/60);


   if(Da<=300)
   {
    if(Da>=100&&Da<=300)
    {
    //Blinker.print("Wh", Da);
    Number9.color("#FFA500");
    Number9.print(Da);
    }
    if(Da<200)
    {
    //Blinker.print("Wh", Da);
    Number9.color("#FF0000");
    Number9.print(Da);
    }
   }else
   {
    Number9.print(Da);
    }
    
    //Blinker.print("W",BusPower1);
    
      if(BusPower1>=0)
    {
    Number8.print(BusPower1);
    }else if(BusPower1<0)
    { 
      Number8.color("#FF0000");
      Number8.print(BusPower1);
      }
      
      if(ShuntCurrent1>=0)
    {
      FULL.color("#00FF7F");
      FULL.icon("fas fa-battery-bolt");
      FULL.print(ShuntCurrent1);
    }else
    {
    FULL.color("#FF0000");
    FULL.icon("fal fa-battery-half");
    FULL.print(ShuntCurrent1);
    }

    //Blinker.print("%",ta);
    if(ta<=30)
    {
     if(ta<=30&&ta>=20)
    {
      TA.color("#FFA500");
      TA.icon("fas fa-battery-quarter");
      TA.print(ta);
      }
    if(ta<20)
    {
      TA.color("#FF0000");
      TA.icon("fas fa-battery-quarter");
      TA.print(ta);
      }
    if(ta<=0)
    {
      TA.color("#FF0000");
      TA.icon("fas fa-battery-empty");
      TA.print(ta);
      }
      }else
      {
        if(ta>=100)
       {
        TA.color("#32CD32");
        TA.icon("fas fa-battery-full");
        TA.print(ta);
       }
       if(ta<100&&ta>30)
       {
        TA.color("#00FF7F");
        TA.icon("fas fa-battery-three-quarters");
        TA.print(ta);
       }
        }
  
    if(tem11>=40)
   {
    if(tem11>=40&&tem11<=45)
   {
    TEM.icon("fad fa-temperature-down");
    TEM.color("#00FA9A");
    TEM.print(tem11);//控制器温度
    TEM.text("控制器中温");
   }
   if(tem11>45)
  { 
    TEM.icon("fad fa-temperature-hot");
    TEM.color("#FF4500");
    TEM.print(tem11);//控制器温度
    TEM.text("控制器高温");
  }
   }else
   {
    TEM.icon("fad fa-oil-temp");
    TEM.color("#00FF00");
    TEM.print(tem11);//控制器温度
    TEM.text("控制器温度");
   }

     
    if(Mode==0)
  { 
    if(tem11>=40)
   {
     if(tem11>=40&&tem11<=42)
     {
     TEXT3.color("#7FFFD4");
     TEXT3.print(String("散热风扇转速")+String(String("2250")+String("转/分钟")),"一档运行");
     }
      if(tem11>42&&tem11<=43)
      {
        TEXT3.color("#DAA520");
        TEXT3.print(String("散热风扇转速")+String(String("4500")+String("转/分钟")),"二档运行");
      }
     if(tem11>43&&tem11<=45)
      {
        TEXT3.color("#FF8C00");
        TEXT3.print(String("散热风扇转速")+String(String("6750")+String("转/分钟")),"三档运行");
      }
      if(tem11>45)
      {
        TEXT3.color("#FF0000");
        TEXT3.print(String("散热风扇转速")+String(String("9000")+String("转/分钟")),"满速运行");
      }  
   }else
   {
        TEXT3.color("#32CD32");
        TEXT3.print("散热风扇停止");
        }
  }else if(Mode==1)
  {
    TEXT3.print("风扇手动打开");
    }

   if(Mode1==0) {
  if(BusVoltage>19.8) 
    {
      if(BusVoltage>=20&&digitalRead(D6))  
         {
         TEXT2.color("#32CD32");
         TEXT2.print("输出正常");
         }
      if(BusVoltage<20&&BusVoltage>19.8&&digitalRead(D6))
         {
          TEXT2.color("#FF8C00");
          TEXT2.print("输出正常1");
          } else if(BusVoltage<20&&BusVoltage>19.8&&!digitalRead(D6))
          {
           TEXT2.color("#FF8C00");
           TEXT2.print("输出等待");
            }  
    } else if(!digitalRead(D6))
    {  
         TEXT2.color("#FF0000");
         TEXT2.icon("fad fa-siren-on");
         TEXT2.print("低电压保护");    
    }else{
         TEXT2.color("#FF0000");
         TEXT2.icon("fad fa-siren-on");
         TEXT2.print("输出故障");  
      }
    
   }else if(Mode1==1&&!digitalRead(D6))
   {
    TEXT2.color("#FF0000");
    TEXT2.icon("fad fa-siren-on");
    TEXT2.print("手动关闭");
    }

       if(Mode2==0) {
  if(BusVoltage>19.8) 
    {
      if(BusVoltage>=20&&digitalRead(D7))  
         {
         TEXT4.color("#32CD32");
         TEXT4.print("输出正常");
         }
      if(BusVoltage<20&&BusVoltage>19.8&&digitalRead(D7))
         {
          TEXT4.color("#FF8C00");
          TEXT4.print("输出正常1");
          } else if(BusVoltage<20&&BusVoltage>19.8&&!digitalRead(D7))
          {
           TEXT4.color("#FF8C00");
           TEXT4.print("输出等待");
            }  
    } else if(!digitalRead(D7))
    {  
         TEXT4.color("#FF0000");
         TEXT4.icon("fad fa-siren-on");
         TEXT4.print("低电压保护");    
    }else{
         TEXT4.color("#FF0000");
         TEXT4.icon("fad fa-siren-on");
         TEXT4.print("输出故障");  
      }
    
   }else if(Mode2==1&&!digitalRead(D7))
   {
    TEXT4.color("#FF0000");
    TEXT4.icon("fad fa-siren-on");
    TEXT4.print("手动关闭");
    }

    //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}



String rts()//计算运行时间
    {
    rt =Blinker.runTime();
   
    String fh;
    Blinker.delay(100);
    if(rt >= 86400)//天数
    {r = rt / 86400;
     e = rt / 3600 - r*24;
     f = rt / 60 - r*1440 - e*60;
     s = rt - r*86400 - e*3600 - f*60;}
    else if(rt >= 3600)
    {r = 0;
     e = rt / 3600;
     f = rt / 60 - e*60;
     s = rt - e*3600 - f*60;}
    else
    {r = 0;
     e = 0;
     f = rt / 60;
     s = rt - f*60;}
     
    //BLINKER_LOG(r," ",e," ",f," ",s);//输出数据测试
    
    if(f==0 & e==0 & r==0)
    {fh = String("")+ s +"秒";}
    else if(r == 0 & e == 0 )
    {fh = String("")+ f + "分" + s +"秒";}
    else if(r == 0)
    {fh = String("")+ e + "时" + f + "分" + s +"秒"; }
    else
    {fh = String("")+ r + "天" + e + "时" + f + "分" + s +"秒";}

    return(fh);
    }

void connectWiFi(){
  //WiFi.begin(ssid, password);                  // 启动网络连接
  //Serial.print("Connecting to ");              // 串口监视器输出网络连接信息
  //Serial.print(ssid); Serial.println(" ...");  // 告知用户NodeMCU正在尝试WiFi连接
  
  int i = 0;                                   // 这一段程序语句用于检查WiFi是否连接成功
  while (WiFi.status() != WL_CONNECTED) {      // WiFi.status()函数的返回值是由NodeMCU的WiFi连接状态所决定的。 
    delay(1000);                               // 如果WiFi连接成功则返回值为WL_CONNECTED                       
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_wqy16_t_gb2312);
  u8g2.setCursor(18, 14);
  u8g2.print("WIFI连接时间");
  u8g2.setFont(u8g2_font_logisoso24_tr);     //u8g2_font_ncenB14_tf
  u8g2.setCursor(56, 55);
  u8g2.print(i++);                               // 这个读秒是通过变量i每隔一秒自加1来实现的。
  u8g2.sendBuffer();                           // 此处通过While循环让NodeMCU每隔一秒钟检查一次WiFi.status()函数返回值
  }                                            // 同时NodeMCU将通过串口监视器输出连接时长读秒。
  u8g2.clearBuffer();                           // WiFi连接成功后
  u8g2.setFont(u8g2_font_wqy16_t_gb2312);        // NodeMCU将通过串口监视器输出"连接成功"信息。
  u8g2.setCursor(32, 20);                        // 同时还将输出NodeMCU的IP地址。这一功能是通过调用
  u8g2.print("连接成功");                        // WiFi.localIP()函数来实现的。该函数的返回值即NodeMCU的IP地址。
  u8g2.setFont(u8g2_font_unifont_t_chinese2);
  u8g2.setCursor(0, 50);
  u8g2.print("IP:");
  u8g2.setCursor(22, 50);
  u8g2.print(WiFi.localIP());
  u8g2.sendBuffer();
  delay(800);           
}
/**********ADC测温函数********/ 
   void Ntctest()//控制器温度测量
{
  val= analogRead(A0);
  V_NTC = (double)val / 1024;
  R_NTC = (Rs * V_NTC) / (Vcc - V_NTC);
  R_NTC = log(R_NTC);
  tem11 = 1 / (0.001129148 + (0.000234125 + (0.0000000876741 * R_NTC * R_NTC ))* R_NTC );
  tem11 = tem11 - 273.15;
  }
/**********全部显示函数********/ 
 void displayALL()
 {
  
   time4 = millis();
    if ((time4 - time3) >= 500)
    {
      time3 = time4;
      time5 = millis();
      if((time5-time7)/1000<=10)
      {
      u8g2.clearBuffer(); 
      batteryDespaly();
      // clear the internal memory
      u8g2.setFont(u8g2_font_ncenB14_tf );
      u8g2.setCursor(70, 14);         // transfer internal memory to the display
      u8g2.print("V");
      u8g2.setCursor(113, 30);
      u8g2.print("A");
      u8g2.setCursor(110, 46);
      u8g2.print("W");
      u8g2.setCursor(83, 64);
      u8g2.print("mAh");



      u8g2.setCursor(0, 14);
      u8g2.print(BusVoltage, 3);


      u8g2.setCursor(0, 30);
      u8g2.print(ShuntCurrent, 3);


      u8g2.setCursor(0, 46);
      u8g2.print(BusPower, 3);

      u8g2.setCursor(0, 64);
      u8g2.print(CapaPower);
      u8g2.sendBuffer();
      
   //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
      }
  
 
      time6 = millis();
      if((time6-time7)/1000>10&&(time6-time7)/1000<=15)
 {

      if(BusPower1>-10&&BusPower1<100)
      {
      u8g2.clearBuffer();
      u8g2.setFont(u8g2_font_wqy16_t_gb2312);
      u8g2.setCursor(0, 14);
      u8g2.print("峰值功率:");
      u8g2.setCursor(73,14);
      u8g2.print((double)BusPower1);
      u8g2.setCursor(115,14);
      u8g2.print("W");
      }else
       {
      u8g2.clearBuffer();
      u8g2.setFont(u8g2_font_wqy16_t_gb2312);
      u8g2.setCursor(0, 14);
      u8g2.print("峰值功率:");
      u8g2.setCursor(73,14);
      u8g2.print((int)BusPower1);
      u8g2.setCursor(115,14);
      u8g2.print("W");
      } 
      u8g2.setFont(u8g2_font_logisoso24_tr);
      u8g2.setCursor(15, 44);
      u8g2.print(tem11);
      u8g2.drawCircle(90,20,2,U8G2_DRAW_ALL);
      //这里我打不出来℃所以画一个圆上去
      u8g2.setCursor(95,44);
      u8g2.print("C");

      u8g2.setFont(u8g2_font_wqy16_t_gb2312);
      u8g2.setCursor(0, 63);
      u8g2.print("峰值电流:");
      u8g2.setCursor(73, 63);
      u8g2.print(ShuntCurrent1);
      u8g2.setCursor(115, 64);
      u8g2.print("A");
      u8g2.sendBuffer();

    }
    if((time6-time7)/1000>15)
      {time7 = time6;} 
    //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}
  
  }
 /**********显示电池图标函数********/   
 void  batteryDespaly()
 {
  if(ShuntCurrent>0)
  {
if(ta>=100)
{
  u8g2.setFont(u8g2_font_wqy12_t_gb2312b);
  u8g2.setCursor(100, 12);
  u8g2.print("%");
  u8g2.setCursor(83, 12);
  u8g2.print((int)ta); //显示电量百分比
  }else if(ta<10){
  u8g2.setFont(u8g2_font_wqy12_t_gb2312b);
  u8g2.setCursor(100, 12);
  u8g2.print("%");
  u8g2.setCursor(92, 12);
  u8g2.print((int)ta); //显示电量百分比
  }else
  {
  u8g2.setFont(u8g2_font_wqy12_t_gb2312b);
  u8g2.setCursor(100, 12);
  u8g2.print("%");
  u8g2.setCursor(87, 12);
  u8g2.print((int)ta); //显示电量百分比
  }
  u8g2.drawXBMP(110, 2, 18,12, Imagecharge); //充电显示
  }else {
      
if(ta>=100)
{
  u8g2.setFont(u8g2_font_wqy12_t_gb2312b);
  u8g2.setCursor(100, 12);
  u8g2.print("%");
  u8g2.setCursor(83, 12);
  u8g2.print((int)ta); //显示电量百分比
  }else if(ta<10){
  u8g2.setFont(u8g2_font_wqy12_t_gb2312b);
  u8g2.setCursor(100, 12);
  u8g2.print("%");
  u8g2.setCursor(92, 12);
  u8g2.print((int)ta); //显示电量百分比
  }else
  {
  u8g2.setFont(u8g2_font_wqy12_t_gb2312b);
  u8g2.setCursor(100, 12);
  u8g2.print("%");
  u8g2.setCursor(87, 12);
  u8g2.print((int)ta); //显示电量百分比
  }
  
  BUS_Int=(int)((BusVoltage-19.8)/0.36);
  if (BUS_Int < 1)
  { 
    BUS_Int = 0;
  }
  if (BUS_Int>15)
  { 
    BUS_Int = 15;
  }
  
   if(BUS_Int==0)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image0); //电量显示
  }else if(BUS_Int==1)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image1); //电量显示
  }else if(BUS_Int==2)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image2); //电量显示
  }else if(BUS_Int==3)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image3); //电量显示
  } else if(BUS_Int==4)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image4); //电量显示
  } else if(BUS_Int==5)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image5); //电量显示
  } else if(BUS_Int==6)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image6); //电量显示
  } else if(BUS_Int==7)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image7); //电量显示
  } else if(BUS_Int==8)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image8); //电量显示
  } else if(BUS_Int==9)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image9); //电量显示
  } else if(BUS_Int==10)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image10); //电量显示
  } else if(BUS_Int==11)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image11); //电量显示
  } else if(BUS_Int==12)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image12); //电量显示
  } else if(BUS_Int==13)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image13); //电量显示
  } else if(BUS_Int==14)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image14); //电量显示
  } else if(BUS_Int==15)
  {
    u8g2.drawXBMP(110, 3, 18,10, Image15); //电量显示
  } 
    }
 }
  

void setup()
{
    Serial.begin(115200);

    BLINKER_DEBUG.stream(Serial);
    BLINKER_DEBUG.debugAll();
    Blinker.begin(auth, ssid, pswd);
    Blinker.attachHeartbeat(heartbeat);
    Blinker.attachDataStorage(dataStorage);
    BlinkerMIOT.attachPowerState(miotPowerState); //小爱电源控制
    pinMode(D7,OUTPUT);
    digitalWrite(D7, LOW);
    pinMode(D6, OUTPUT);
    digitalWrite(D6, LOW);
    Button2.attach(button2_callback);//绑定按键回调
    Button3.attach(button3_callback);//绑定按键回调
    Button6.attach(button6_callback);//绑定按键回调
    Button5.attach(button5_callback);//绑定按键回调
    Button4.attach(button4_callback);//绑定按键回调
    Blinker.attachData(dataRead);
    attachInterrupt(digitalPinToInterrupt(touchPin), touchDownInterrupt, RISING);
    delay(500);
    
/*****************************************************/
    Serial.println("Initialize INA226");
    Serial.println("-----------------------------------------------");

    // Default INA226 address is 0x40
    ina.begin();

    // Configure INA226
    ina.configure(INA226_AVERAGES_128, INA226_BUS_CONV_TIME_1100US, INA226_SHUNT_CONV_TIME_1100US, INA226_MODE_SHUNT_BUS_CONT);

    // Calibrate INA226. Rshunt = 0.002 ohm, Max excepted current =40.95A
    ina.calibrate(0.002,40.95);

    // Display configuration
    checkConfig();

    Serial.println("-----------------------------------------------");


    u8g2.begin();
    u8g2.enableUTF8Print();
    //u8g2.setFont(u8g2_font_ncenB08_tr); // choose a suitable font
    //u8g2.setFont(u8g2_font_ncenB14_tf ); // choose a suitable font   u8g2_font_ncenB14_tf
    //显示等待WIFI连接
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_unifont_t_chinese2);
    u8g2.setCursor(0, 14);
    u8g2.print("Waiting for WiFi");
    u8g2.setCursor(0, 30);
    u8g2.print("connection...");
    u8g2.sendBuffer();
    
    connectWiFi();

/*****************************************************/

}


void loop()
{
    Blinker.run();
  /******************************************/
  
    powerMode();//外部按键程序
    
    time2 = millis(); 
 
    if ((time2 - time1) >= 10)
    {
      BusVoltage = ina.readBusVoltage();
      ShuntCurrent = ina.readShuntCurrent();
      BusPower = ina.readBusPower();
      Sa  =  ShuntCurrent * (time2 - time1) / 3600;
      time1 = time2;
      CapaPower   = CapaPower + Sa;
      Da   =  Da + BusVoltage * Sa / 1000;
      ta=(BusVoltage-19.8)/5.4*100;
        if(ta>=100)
      {
        ta=100;
        }
        if(ta<=0)
        {
          ta=0;
        }
      if(ShuntCurrent>=0){
     if (BusPower>=BusPower1)
   {
       BusPower1 = BusPower;
    }
    if(ShuntCurrent>=ShuntCurrent1)
    {
      ShuntCurrent1=ShuntCurrent;
      }
      }else if(ShuntCurrent<0)
      {  BusPower2=(0-BusPower);
         if (BusPower1>=BusPower2)
   {
       BusPower1 =BusPower2;
    }
     if(ShuntCurrent<ShuntCurrent1)
    {
      ShuntCurrent1=ShuntCurrent;
      }
        }

     /*NTC温度计算*/
     Ntctest();//ADC端口采集温度
     Wendu=tem11;
     
    time9 = millis();
    if((time9-time8)>=2000)
   {
    time8=time9;
   if(BusVoltage<19.8)
   {
   Blinker.notify(String("电压过低！")+String(String(BusVoltage)+String("V")));

   
   }
   if(BusVoltage>25.2)
   {
   Blinker.notify(String("电压过高！")+String(String(BusVoltage)+String("V")));

   }
    }
   

   if(Mode==0)
  { 
  if (tem11>=40) {
    // 打开风扇
     // forward();  //执行前进(正转)函数
     //analogWriteRange(1023);
   //byte speed=(tem11-39)*6.22;
   //analogWrite(IA,speed);  
 if(tem11>=40&&tem11<=42)
{  
   analogWrite(IA,63.75); 
   
}
if(tem11>42&&tem11<=43)
{  
   analogWrite(IA,127.5); 
   
}
if(tem11>43&&tem11<=45)
{  
   analogWrite(IA,191.25);
    
}
if(tem11>45)
{  
   analogWrite(IA,255);
   
}
  } 
  else
 {
   //关闭风扇
   //byte speed=0;
   //analogWrite(IA,speed);  
   analogWrite(IA,0);  
  
    //digitalWrite(IA, LOW);
    //TEXT3.print("风扇关闭");
  }
    }
    }

   if(Mode1==0)
 {   
   if (BusVoltage<=19.8) 
    {
        digitalWrite(D6, LOW);//关闭输出
        // 反馈开关状态
         //TEXT2.print("低电压保护");
    } 
    if(BusVoltage>=20){
       digitalWrite(D6, HIGH);//打开输出
        // 反馈开关状态
         //TEXT2.print("输出打开");
    }
}

 if(Mode2==0)
 {   
   if (BusVoltage<=19.8) 
    {
        digitalWrite(D7, LOW);//关闭输出
        // 反馈开关状态
         //TEXT2.print("低电压保护");
    } 
    if(BusVoltage>=20){
       digitalWrite(D7, HIGH);//打开输出
        // 反馈开关状态
         //TEXT2.print("输出打开");
    }
}

 
    if(Displaymode==0)
    {
      displayALL();
      }
}

/**
 * 按键按下去的中断*1
 * 
 */
ICACHE_RAM_ATTR void touchDownInterrupt()
{
  // 如果已经按下过一次，且第二次按下的时间不超过150ms则表示双击
  if (isOne && millis() - firstTouchTime <= 150)
  {
    isOne = 0;
    isDouble = 1;
    touchStatus = 2;
  }
  // 记录按下的时间
  touchDownTime = millis();
  attachInterrupt(digitalPinToInterrupt(touchPin), touchUpInterrupt, FALLING);
  
}

/**
 * 按键弹起来的中断
 * 
 */
ICACHE_RAM_ATTR void touchUpInterrupt()
{
  // 记录按键按起时间
  touchUpTime = millis();
  // 按键按下到按起时间超过700毫秒则表示处于长按状态
  if ((touchUpTime - touchDownTime) > 700)
  {
    touchStatus = 3;
  }
  else if (isDouble)
  {
    isDouble = 0;
  }
  else
  {
    isOne = 1;
    firstTouchTime = millis();
  }
  attachInterrupt(digitalPinToInterrupt(touchPin), touchDownInterrupt, RISING);
}
