/// @brief VinhPhat
/// @file 7Seg.h
/// @date 2023-10-25
/// @brief Header file for 7-segment display functions
/// Shift register control for 7-segment displays 2 rows x 4 digits    

void latch();
void shiftOut4Row(uint8_t dataPin0, uint8_t dataPin1, uint8_t dataPin2, uint8_t clockPin, uint8_t bitOrder, uint8_t val0, uint8_t val1, uint8_t val2);
void PrintSeg(uint8_t val0, uint8_t val1, uint8_t val2);
void displays(int Value0, int Value1, byte dataPin0, byte dataPin1,byte dataPin2,byte clockPin,byte latchPin,int dotint1);
#define DEBUG_PIPE SERIAL_PIPE
#define LOG(string) {Serial.print(string);}
#define LOGLN(string) {Serial.println(string);}
#define LED7segBoardV14

////////////////////////////////////////////////////////////////
  //0 main display||1 test||2 setting||3 ConFi||4 Read ID||
#define AutoDetect    0
#define ModGateway    1
#define ModuleV140    2
#define ModuleV141    3
#define ModuleV130    4
#define ModuleV129    5

////////////////////////////// Board type 
#ifdef LED7segBoardV11
  #define SEGMENT_A         0x40 //OK  //m� vi tri thanh A theo format 595
  #define SEGMENT_D         0x02 //OK
  #define SEGMENT_C         0x04 //OK
  #define SEGMENT_G         0x08 //OK
  #define SEGMENT_F         0x10 //OK
  #define SEGMENT_H         0x20 //OK
  #define SEGMENT_E         0x01 //OK
  #define SEGMENT_B         0x80 //OK
#endif //LED7segBoardV11

#ifdef LED7segBoardV12
  #define SEGMENT_G         0x80 //OK-0
  #define SEGMENT_F         0x40 //OK-1
  #define SEGMENT_H         0x20 //OK-2
  #define SEGMENT_A         0x10 //OK-3 
  #define SEGMENT_B         0x08 //OK-4
  #define SEGMENT_E         0x04 //OK-5
  #define SEGMENT_D         0x02 //OK-6
  #define SEGMENT_C         0x01 //OK-7
#endif //LED7segBoardV12

#ifdef LED7segBoardV14


  byte SEGMENT_A =         0x0; //OK-3 
  byte SEGMENT_B =         0x0; //OK-4
  byte SEGMENT_C =         0x0; //OK-7
  byte SEGMENT_D =         0x0; //OK-6
  byte SEGMENT_E =         0x0; //OK-5
  byte SEGMENT_F =         0x0; //OK-1
  byte SEGMENT_G =         0x0; //OK-0
  byte SEGMENT_H =         0x0; //OK-2
  byte LED7SEG[8] = {SEGMENT_A,SEGMENT_B,SEGMENT_C,SEGMENT_D,SEGMENT_E,SEGMENT_F,SEGMENT_G,SEGMENT_H};
  //                        A_____B_____C_____D_____E_____F_____G_____H
  byte V13_7SegCode[8] = {0x10, 0x08, 0x01, 0x02, 0x04, 0x40, 0x80, 0x20};
  byte V14_7SegCode[8] = {0x80, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40};

byte NUMBER_0  =        (SEGMENT_D|SEGMENT_E|SEGMENT_F|SEGMENT_A|SEGMENT_B|SEGMENT_C);
byte NUMBER_1  =        (SEGMENT_B|SEGMENT_C);
byte NUMBER_2  =        (SEGMENT_D|SEGMENT_E|SEGMENT_G|SEGMENT_A|SEGMENT_B);
byte NUMBER_3  =        (SEGMENT_A|SEGMENT_B|SEGMENT_C|SEGMENT_D|SEGMENT_G);
byte NUMBER_4  =        (SEGMENT_C|SEGMENT_G|SEGMENT_B|SEGMENT_F);
byte NUMBER_5  =        (SEGMENT_A|SEGMENT_C|SEGMENT_D|SEGMENT_F|SEGMENT_G);
byte NUMBER_6  =        (SEGMENT_D|SEGMENT_C|SEGMENT_E|SEGMENT_A|SEGMENT_F|SEGMENT_G);
byte NUMBER_7  =        (SEGMENT_C|SEGMENT_A|SEGMENT_B);
byte NUMBER_8  =        (SEGMENT_D|SEGMENT_E|SEGMENT_F|SEGMENT_A|SEGMENT_B|SEGMENT_C|SEGMENT_G);
byte NUMBER_9  =        (SEGMENT_D|SEGMENT_B|SEGMENT_G|SEGMENT_C|SEGMENT_F|SEGMENT_A);
byte CHARACTER_A =       (SEGMENT_B|SEGMENT_C|SEGMENT_A|SEGMENT_E|SEGMENT_F|SEGMENT_G);
byte CHARACTER_b =       (SEGMENT_D|SEGMENT_C|SEGMENT_G|SEGMENT_F|SEGMENT_E);
byte CHARACTER_P =       (SEGMENT_B|SEGMENT_E|SEGMENT_G|SEGMENT_A|SEGMENT_F);
byte CHARACTER_O =       NUMBER_0;
byte CHARACTER_PASSWORD =       SEGMENT_G;
byte Seg1[11];
byte Seg[11];

// #define NUMBER_0_13          (SEGMENT_D13|SEGMENT_E13|SEGMENT_F13|SEGMENT_A13|SEGMENT_B13|SEGMENT_C13)
// #define NUMBER_1_13          (SEGMENT_B13|SEGMENT_C13)
// #define NUMBER_2_13          (SEGMENT_D13|SEGMENT_E13|SEGMENT_G13|SEGMENT_A13|SEGMENT_B13)
// #define NUMBER_3_13          (SEGMENT_A13|SEGMENT_B13|SEGMENT_C13|SEGMENT_D13|SEGMENT_G13)
// #define NUMBER_4_13          (SEGMENT_C13|SEGMENT_G13|SEGMENT_B13|SEGMENT_F13)
// #define NUMBER_5_13          (SEGMENT_A13|SEGMENT_C13|SEGMENT_D13|SEGMENT_F13|SEGMENT_G13)
// #define NUMBER_6_13          (SEGMENT_D13|SEGMENT_C13|SEGMENT_E13|SEGMENT_A13|SEGMENT_F13|SEGMENT_G13)
// #define NUMBER_7_13          (SEGMENT_C13|SEGMENT_A13|SEGMENT_B13)
// #define NUMBER_8_13          (SEGMENT_D13|SEGMENT_E13|SEGMENT_F13|SEGMENT_A13|SEGMENT_B13|SEGMENT_C13|SEGMENT_G13)
// #define NUMBER_9_13          (SEGMENT_D13|SEGMENT_B13|SEGMENT_G13|SEGMENT_C13|SEGMENT_F13|SEGMENT_A13)
// #define LED_OFF_13   0

#endif //LED7segBoardV14

#define ALL_SEGMENT_OFF   0
#define LED_OFF   0


typedef struct SegPin{
    uint8_t segData1;
    uint8_t segData2;
    uint8_t segData3;
    uint8_t segSHCP;
    uint8_t segSTCP;
}SegPin;

  uint8_t MapPin[10] = {25,26, 2,15,19,22,21,27,13, 4};

SegPin segPin;

byte Debug7Seg = 1;
byte sevenSegModuleType = 3;
//const byte Seg13[11] = {NUMBER_0_13,NUMBER_1_13,NUMBER_2_13,NUMBER_3_13,NUMBER_4_13,NUMBER_5_13,NUMBER_6_13,NUMBER_7_13,NUMBER_8_13,NUMBER_9_13,LED_OFF_13};


void AddData7Seg(byte type,bool boardbig);
void REMOVE_ZERO();

//////////////////////////////////////////////////////////////////////////
void shiftOut4Row(uint8_t dataPin0, uint8_t dataPin1, uint8_t dataPin2, uint8_t clockPin, uint8_t bitOrder, uint8_t val0, uint8_t val1, uint8_t val2) {
    uint8_t i;
    pinMode(dataPin0, OUTPUT);
    for(i = 0; i < 8; i++) {
        if(bitOrder == LSBFIRST){
            digitalWrite(dataPin0, !!(val0 & (1 << i)));
            digitalWrite(dataPin1, !!(val1 & (1 << i)));
            digitalWrite(dataPin2, !!(val2 & (1 << i)));
        }
        else{
            digitalWrite(dataPin0, !!(val0 & (1 << (7 - i))));
            digitalWrite(dataPin1, !!(val1 & (1 << (7 - i))));
            digitalWrite(dataPin2, !!(val2 & (1 << (7 - i))));
        }
        digitalWrite(clockPin, HIGH);
        digitalWrite(clockPin, LOW);
    }
}

void PrintSeg(uint8_t val0, uint8_t val1, uint8_t val2) {
  shiftOut4Row(segPin.segData1,segPin.segData2,segPin.segData3, segPin.segSHCP, LSBFIRST,  val0, val1, val2);
}


uint8_t ConvertToLed7Segment(uint8_t value);
bool StateFlash = true;

void displays(int Value0, int Value1, int OTvalue_H, int OTvalue_L, byte dataPin0, byte dataPin1 , byte dataPin2 ,byte clockPin,byte latchPin,int dotint1, uint8_t numberFlash, uint8_t menu) {
  static unsigned long funcPinPressTime = millis();
  if (numberFlash > 3) numberFlash = 3;
  if ( millis() - funcPinPressTime > 300 ){funcPinPressTime = millis();
    // Serial.printf ( "Plan: %d | Result: %d Pin [data1: %d , data2: %d, Clk: %d, Latch: %d]", Value0, Value1, dataPin0, dataPin1, clockPin, latchPin );
    // Serial.println();
    StateFlash = !StateFlash;
  }
  
  byte *array0= new byte[4];//Lookline_PROG.Plan
  byte *array1= new byte[4];//Lookline_PROG.Result 
  byte *array2= new byte[4];//O.T
  if(sevenSegModuleType == ModuleV130){ 
    AddData7Seg(0,true);
    AddData7Seg(0,false);
  }
  if(sevenSegModuleType == ModuleV140){ 
    AddData7Seg(1,true);
    AddData7Seg(0,false);
  }
  if(sevenSegModuleType == ModuleV141){ 
    AddData7Seg(1,true);
    AddData7Seg(1,false);
  }
  for (byte i = 0; i < 4; i++) {
    //Lấy các chữ số từ phải quá trái
    array0[i] = (byte)(Value0 % 10UL);
    Value0 = (unsigned long)(Value0 /10UL);
  }
  for (byte i = 0; i < 4; i++) {
    //Lấy các chữ số từ phải quá trái
    array1[i] = (byte)(Value1 % 10UL);
    Value1 = (unsigned long)(Value1 /10UL);
  }
  //caculaOT();//not enb 
  if (OTvalue_H > 100)
  {   
  if(sevenSegModuleType == ModuleV130){ 
    array2[1] = Seg1[OTvalue_H % 10];
    array2[2] = Seg1[(OTvalue_H / 10) % 10];
    array2[3] = Seg1[((OTvalue_H / 100) % 10)];
  }//if(sevenSegModuleType == ModuleV141)
  if(sevenSegModuleType == ModuleV140){ 
    array2[2] = Seg1[OTvalue_H % 10];
    array2[1] = Seg1[(OTvalue_H / 10) % 10];
    array2[0] = Seg1[((OTvalue_H / 100) % 10)];
  }//if(sevenSegModuleType == ModuleV140){ 
    
  if(sevenSegModuleType == ModuleV141){ 
    array2[1] = Seg1[OTvalue_H % 10];
    array2[2] = Seg1[(OTvalue_H / 10) % 10];
    array2[3] = Seg1[((OTvalue_H / 100) % 10)];
  }//if(sevenSegModuleType == ModuleV141){ 
}
  else if (OTvalue_H > 10)
  {  
    if(sevenSegModuleType == ModuleV130){ 
      array2[1] = Seg1[(OTvalue_L/ 10)%10];
      array2[2] = Seg1[(OTvalue_H % 10)] | SEGMENT_H;
      array2[3] = Seg1[(OTvalue_H / 10)%10];
    }//if(sevenSegModuleType == ModuleV140){  
    if(sevenSegModuleType == ModuleV140){ 
      array2[2] = Seg1[(OTvalue_L/ 10)%10];
      array2[1] = Seg1[(OTvalue_H % 10)] | SEGMENT_H;
      array2[0] = Seg1[(OTvalue_H / 10)%10];
    }//if(sevenSegModuleType == ModuleV140){ 

    if(sevenSegModuleType == ModuleV141){ 
      array2[1] = Seg1[(OTvalue_L/ 10)%10];
      array2[2] = Seg1[(OTvalue_H % 10)] | SEGMENT_H;
      array2[3] = Seg1[(OTvalue_H / 10)%10];
    }//if(sevenSegModuleType == ModuleV141){
  }
  else
  {
    if(sevenSegModuleType == ModuleV130){ 
      array2[1] = Seg1[OTvalue_L% 10];
      array2[2] = Seg1[(OTvalue_L/ 10)%10];
      array2[3] = Seg1[(OTvalue_H % 10)] | SEGMENT_H;
    }//if(sevenSegModuleType == ModuleV140){ 
    if(sevenSegModuleType == ModuleV140){ 
      array2[2] = Seg1[OTvalue_L% 10];
      array2[1] = Seg1[(OTvalue_L/ 10)%10];
      array2[0] = Seg1[(OTvalue_H % 10)] | SEGMENT_H;
    }//if(sevenSegModuleType == ModuleV140){ 
      
    if(sevenSegModuleType == ModuleV141){ 
      array2[1] = Seg1[OTvalue_L% 10];
      array2[2] = Seg1[(OTvalue_L/ 10)%10];
      array2[3] = Seg1[(OTvalue_H % 10)] | SEGMENT_H;
    }//if(sevenSegModuleType == ModuleV141){ 
  }

  digitalWrite( latchPin, LOW );

  if(sevenSegModuleType == ModuleV130){ 
    for (byte i = 0; i < 4; i++) {
    if (array0[1] == 0 && array0[2] == 0 && array0[3] == 0) { array0[3] = 10; array0[2] = 10; array0[1] = 10;}//hang ngan = 0 thi ko hien thi
    if (array0[1] >= 0 && array0[2] == 0 && array0[3] == 0) { array0[3] = 10; array0[2] = 10;}//hang tram = 0 thi hang tram va ngan ko hien thi
    if (array0[1] >= 0 && array0[2] >= 0 && array0[3] == 0) { array0[3] = 10; }//hang chuc = 0 thi hang tram, ngan&&chuc ko hien thi
   //if(dotint == 0) shiftOut(dataPin, clockPin, LSBFIRST, Seg[array[i]]);//xuat data ra led ko có chấm
    if (array1[1] == 0 && array1[2] == 0 && array1[3] == 0) { array1[3] = 10; array1[2] = 10; array1[1] = 10;}//hang ngan = 0 thi ko hien thi
    if (array1[1] >= 0 && array1[2] == 0 && array1[3] == 0) { array1[3] = 10; array1[2] = 10;}//hang tram = 0 thi hang tram va ngan ko hien thi
    if (array1[1] >= 0 && array1[2] >= 0 && array1[3] == 0) { array1[3] = 10; }//hang chuc = 0 thi hang tram, ngan&&chuc ko hien thi
   //if(dotint == 0) shiftOut(dataPin, clockPin, LSBFIRST, Seg[array[i]]);//xuat data ra led ko có chấm
     if(i == dotint1 && dotint1 > 0){ 
       shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, Seg[array0[i]], (Seg[array1[i]] | SEGMENT_H), Seg[array2[i]] ); }// vi tri dặt dấu chấm là "dotint0"
     else {
       shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, Seg[array0[i]], Seg[array1[i]], Seg[array2[i]]); 
     }
    }
  }//if(sevenSegModuleType == ModuleV30){ 
  if(sevenSegModuleType == ModuleV140){ 
    for (int i = 4; i > -1; i--){
    if (array0[1] == 0 && array0[2] == 0 && array0[3] == 0) { array0[3] = 10; array0[2] = 10; array0[1] = 10;}//hang ngan = 0 thi ko hien thi
    if (array0[1] >= 0 && array0[2] == 0 && array0[3] == 0) { array0[3] = 10; array0[2] = 10;}//hang tram = 0 thi hang tram va ngan ko hien thi
    if (array0[1] >= 0 && array0[2] >= 0 && array0[3] == 0) { array0[3] = 10; }//hang chuc = 0 thi hang tram, ngan&&chuc ko hien thi
   //if(dotint == 0) shiftOut(dataPin, clockPin, LSBFIRST, Seg[array[i]]);//xuat data ra led ko có chấm
    if (array1[1] == 0 && array1[2] == 0 && array1[3] == 0) { array1[3] = 10; array1[2] = 10; array1[1] = 10;}//hang ngan = 0 thi ko hien thi
    if (array1[1] >= 0 && array1[2] == 0 && array1[3] == 0) { array1[3] = 10; array1[2] = 10;}//hang tram = 0 thi hang tram va ngan ko hien thi
    if (array1[1] >= 0 && array1[2] >= 0 && array1[3] == 0) { array1[3] = 10; }//hang chuc = 0 thi hang tram, ngan&&chuc ko hien thi
   //if(dotint == 0) shiftOut(dataPin, clockPin, LSBFIRST, Seg[array[i]]);//xuat data ra led ko có chấm
     if(i == dotint1 && dotint1 > 0){ 
       shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, Seg[array0[i]], (Seg[array1[i]]), Seg[array2[i]] | SEGMENT_H ); }// vi tri dặt dấu chấm là "dotint0"
     else {
       shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, Seg[array0[i]], Seg[array1[i]], Seg[array2[i]]);
     }
    }   
  }//if(sevenSegModuleType == ModuleV140 || sevenSegModuleType == ModuleV130){ 
  if(sevenSegModuleType == ModuleV141){ 
    if ( menu == 6) {
      shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, ConvertToLed7Segment('f'), ConvertToLed7Segment('5'), ConvertToLed7Segment(' '));
      shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, ConvertToLed7Segment('o'), ConvertToLed7Segment('2'), ConvertToLed7Segment(' '));
      shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, ConvertToLed7Segment('S'), ConvertToLed7Segment('0'), ConvertToLed7Segment(' '));
      shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, ConvertToLed7Segment('i'), ConvertToLed7Segment('2'), ConvertToLed7Segment(' '));
    } else if ( menu == 5) {
      shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, ConvertToLed7Segment('-'), ConvertToLed7Segment(' '), ConvertToLed7Segment(' ') );
      shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, ConvertToLed7Segment('-'), ConvertToLed7Segment(' '), ConvertToLed7Segment(' ') );
      shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, ConvertToLed7Segment('-'), ConvertToLed7Segment(' '), ConvertToLed7Segment(' ') );
      shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, ConvertToLed7Segment('-'), ConvertToLed7Segment(' '), ConvertToLed7Segment(' ') );
    } else if ( menu == 4) {
      shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, ConvertToLed7Segment(' '), ConvertToLed7Segment(' '), ConvertToLed7Segment(' ') );
      shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, ConvertToLed7Segment('T'), ConvertToLed7Segment('P'), ConvertToLed7Segment(' ') );
      shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, ConvertToLed7Segment('E'), ConvertToLed7Segment('U'), ConvertToLed7Segment(' ') );
      shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, ConvertToLed7Segment('S'), ConvertToLed7Segment(' '), ConvertToLed7Segment(' ') );
    } else if ( menu < 3) {
      for (byte i = 0; i < 4; i++) {
        if (array0[1] == 0 && array0[2] == 0 && array0[3] == 0) { array0[3] = 10; array0[2] = 10; array0[1] = 10;}//hang ngan = 0 thi ko hien thi
        if (array0[1] >= 0 && array0[2] == 0 && array0[3] == 0) { array0[3] = 10; array0[2] = 10;}//hang tram = 0 thi hang tram va ngan ko hien thi
        if (array0[1] >= 0 && array0[2] >= 0 && array0[3] == 0) { array0[3] = 10; }//hang chuc = 0 thi hang tram, ngan&&chuc ko hien thi
      //if(dotint == 0) shiftOut(dataPin, clockPin, LSBFIRST, Seg[array[i]]);//xuat data ra led ko có chấm
        if (array1[1] == 0 && array1[2] == 0 && array1[3] == 0) { array1[3] = 10; array1[2] = 10; array1[1] = 10;}//hang ngan = 0 thi ko hien thi
        if (array1[1] >= 0 && array1[2] == 0 && array1[3] == 0) { array1[3] = 10; array1[2] = 10;}//hang tram = 0 thi hang tram va ngan ko hien thi
        if (array1[1] >= 0 && array1[2] >= 0 && array1[3] == 0) { array1[3] = 10; }//hang chuc = 0 thi hang tram, ngan&&chuc ko hien thi
        if ( menu == 1 && array0[numberFlash] == 10) array0[numberFlash] = 0;
        if ( menu == 2 && array1[numberFlash] == 10) array1[numberFlash] = 0;
      if ( StateFlash ) {
        if(i == dotint1 && dotint1 > 0){ 
          shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, Seg[array0[i]], (Seg[array1[i]] | SEGMENT_H), Seg[array2[i]] ); }// vi tri dặt dấu chấm là "dotint0"
        else {
          shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, Seg[array0[i]], Seg[array1[i]], Seg[array2[i]] ); 
        }
      } else {
        if ( menu == 1) array0[numberFlash] = 10;
        if ( menu == 2) array1[numberFlash] = 10;
        if(i == dotint1 && dotint1 > 0){ 
          shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, Seg[array0[i]], (Seg[array1[i]] | SEGMENT_H), Seg[array2[i]] ); }// vi tri dặt dấu chấm là "dotint0"
        else {
          shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, Seg[array0[i]], Seg[array1[i]], Seg[array2[i]] ); 
        }
      }
      }
    } else if ( menu == 0) {      
      for (byte i = 0; i < 4; i++) {
        if (array0[1] == 0 && array0[2] == 0 && array0[3] == 0) { array0[3] = 10; array0[2] = 10; array0[1] = 10;}//hang ngan = 0 thi ko hien thi
        if (array0[1] >= 0 && array0[2] == 0 && array0[3] == 0) { array0[3] = 10; array0[2] = 10;}//hang tram = 0 thi hang tram va ngan ko hien thi
        if (array0[1] >= 0 && array0[2] >= 0 && array0[3] == 0) { array0[3] = 10; }//hang chuc = 0 thi hang tram, ngan&&chuc ko hien thi
      //if(dotint == 0) shiftOut(dataPin, clockPin, LSBFIRST, Seg[array[i]]);//xuat data ra led ko có chấm
        if (array1[1] == 0 && array1[2] == 0 && array1[3] == 0) { array1[3] = 10; array1[2] = 10; array1[1] = 10;}//hang ngan = 0 thi ko hien thi
        if (array1[1] >= 0 && array1[2] == 0 && array1[3] == 0) { array1[3] = 10; array1[2] = 10;}//hang tram = 0 thi hang tram va ngan ko hien thi
        if (array1[1] >= 0 && array1[2] >= 0 && array1[3] == 0) { array1[3] = 10; }//hang chuc = 0 thi hang tram, ngan&&chuc ko hien thi
      //if(dotint == 0) shiftOut(dataPin, clockPin, LSBFIRST, Seg[array[i]]);//xuat data ra led ko có chấm
        if ( StateFlash ) {
          if(i == dotint1 && dotint1 > 0){ 
            shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, Seg[array0[i]], Seg[array1[i]] ,(Seg[array2[i]] | SEGMENT_H) ); }// vi tri dặt dấu chấm là "dotint0"
          else {
            shiftOut4Row( dataPin0, dataPin1, dataPin2, clockPin, LSBFIRST, Seg[array0[i]], Seg[array1[i]] , Seg[array2[i]] ); 
          }
        }
      }
    }
  }//if(sevenSegModuleType == ModuleV141){ 
   
    
  digitalWrite(latchPin, HIGH);
  free(array0);free(array1);
}



uint8_t ConvertToLed7Segment(uint8_t value)
{
  uint8_t segmentValue = 0;
  //segmentValue = SEGMENT_H;
  if ((value == 0) || (value == '0'))      segmentValue = NUMBER_0;
  else if ((value == 1) || (value == '1'))  segmentValue = NUMBER_1;
  else if ((value == 2) || (value == '2'))  segmentValue = NUMBER_2;
  else if ((value == 3) || (value == '3'))  segmentValue = NUMBER_3;
  else if ((value == 4) || (value == '4'))   segmentValue = NUMBER_4;
  else if ((value == 5) || (value == '5'))  segmentValue = NUMBER_5;
  else if ((value == 6) || (value == '6'))   segmentValue = NUMBER_6;
  else if ((value == 7) || (value == '7'))  segmentValue = NUMBER_7;
  else if ((value == 8) || (value == '8')) segmentValue = NUMBER_8;
  else if ((value == 9) || (value == '9'))   segmentValue = NUMBER_9;
  else if (value == 'A') segmentValue = SEGMENT_A | SEGMENT_B | SEGMENT_C | SEGMENT_E | SEGMENT_F | SEGMENT_G;
  else if (value == 'B') segmentValue = SEGMENT_F | SEGMENT_E | SEGMENT_D | SEGMENT_C | SEGMENT_G;
  else if (value == 'C') segmentValue = SEGMENT_A | SEGMENT_F | SEGMENT_E | SEGMENT_D;
  else if (value == 'c') segmentValue = SEGMENT_G | SEGMENT_E | SEGMENT_D;
  else if ((value == 'D') || (value == 'd')) segmentValue = SEGMENT_B | SEGMENT_C | SEGMENT_D | SEGMENT_E | SEGMENT_G;
  else if ((value == 'E') || (value == 'e'))  segmentValue = SEGMENT_A | SEGMENT_F | SEGMENT_G | SEGMENT_E | SEGMENT_D;
  else if ((value == 'F') || (value == 'f')) segmentValue = SEGMENT_E | SEGMENT_F | SEGMENT_A | SEGMENT_G;
  else if ((value == 'G') || (value == 'g')) segmentValue = SEGMENT_A | SEGMENT_B | SEGMENT_C | SEGMENT_D | SEGMENT_F | SEGMENT_G;
  else if (value == 'H')  segmentValue = SEGMENT_E | SEGMENT_F | SEGMENT_B | SEGMENT_C | SEGMENT_G;
  else if (value == 'h')  segmentValue = SEGMENT_E | SEGMENT_F | SEGMENT_G | SEGMENT_C;
  else if (value == 'I')  segmentValue = SEGMENT_F | SEGMENT_E;
  else if (value == 'i')  segmentValue = SEGMENT_C;
  else if (value == 'J')  segmentValue = SEGMENT_B | SEGMENT_C | SEGMENT_D | SEGMENT_E;
  else if ((value == 'K') || (value == 'k'))  segmentValue = SEGMENT_E | SEGMENT_F | SEGMENT_B | SEGMENT_C;
  else if (value == 'L')  segmentValue = SEGMENT_F | SEGMENT_E | SEGMENT_D;
  else if ((value == 'M') || (value == 'm'))segmentValue = SEGMENT_A | SEGMENT_C | SEGMENT_E;
  else if ((value == 'N') || (value == 'n'))segmentValue = SEGMENT_E | SEGMENT_G | SEGMENT_C;
  else if (value == 'O') segmentValue = SEGMENT_A | SEGMENT_B | SEGMENT_C | SEGMENT_D | SEGMENT_E | SEGMENT_F;
  else if (value == 'o') segmentValue = SEGMENT_G | SEGMENT_C | SEGMENT_D | SEGMENT_E;
  else if (value == 'P')segmentValue = SEGMENT_A | SEGMENT_B | SEGMENT_E |SEGMENT_F | SEGMENT_G | SEGMENT_F;
  else if (value == 'Q')segmentValue = SEGMENT_A | SEGMENT_B | SEGMENT_C | SEGMENT_F | SEGMENT_G;
  else if (value == 'R')  segmentValue = SEGMENT_A | SEGMENT_B | SEGMENT_C | SEGMENT_E | SEGMENT_F | SEGMENT_G;
  else if (value == 'r')  segmentValue = SEGMENT_E | SEGMENT_G;
  else if ((value == 'S') || (value == 's'))  segmentValue = SEGMENT_A | SEGMENT_F | SEGMENT_G | SEGMENT_C | SEGMENT_D;
  else if ((value == 'T') || (value == 't'))  segmentValue = SEGMENT_F | SEGMENT_G | SEGMENT_E | SEGMENT_D;
  else if (value == 'U')segmentValue = SEGMENT_F | SEGMENT_E | SEGMENT_D | SEGMENT_C | SEGMENT_B;
  else if ((value == 'V') || (value == 'v'))segmentValue = SEGMENT_E | SEGMENT_D | SEGMENT_C;


  else if (value == 'u')segmentValue = SEGMENT_E | SEGMENT_D | SEGMENT_C;
  else if ((value == 'X') || (value == 'x')) segmentValue = SEGMENT_E | SEGMENT_F | SEGMENT_G | SEGMENT_B | SEGMENT_C;
  else if ((value == 'Y') || (value == 'y')) segmentValue = SEGMENT_F | SEGMENT_G | SEGMENT_B | SEGMENT_C | SEGMENT_D;
  else if ((value == 'Z') || (value == 'z')) segmentValue = SEGMENT_A | SEGMENT_B | SEGMENT_G | SEGMENT_E | SEGMENT_D;
  else if ((value == 'W') || (value == 'w')) segmentValue = SEGMENT_E | SEGMENT_D | SEGMENT_C;
  else if (value == '.') segmentValue = SEGMENT_H;
  //else if (value == ('t' || LED7_74HC595_DIGIT_DOT))  segmentValue = SEGMENT_F | SEGMENT_G | SEGMENT_E | SEGMENT_D | SEGMENT_H;
  else if (value == '-')segmentValue = SEGMENT_G;
  else if (value == ' ')segmentValue = 0;
  else if (value == ALL_SEGMENT_OFF)segmentValue = 0;
  else if (value == LED_OFF)segmentValue = 0;
  return segmentValue;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void AddData7Seg(byte type,bool boardbig)
{
if(type == 0){for(byte l = 0 ; l < 8 ; l++){LED7SEG[l] = V13_7SegCode[l];}}
if(type == 1){for(byte l = 0 ; l < 8 ; l++){LED7SEG[l] = V14_7SegCode[l];}}
//
SEGMENT_A = LED7SEG[0];
SEGMENT_B = LED7SEG[1];
SEGMENT_C = LED7SEG[2];
SEGMENT_D = LED7SEG[3];
SEGMENT_E = LED7SEG[4];
SEGMENT_F = LED7SEG[5];
SEGMENT_G = LED7SEG[6];
SEGMENT_H = LED7SEG[7];

NUMBER_0  =        (SEGMENT_D|SEGMENT_E|SEGMENT_F|SEGMENT_A|SEGMENT_B|SEGMENT_C);
NUMBER_1  =        (SEGMENT_B|SEGMENT_C);
NUMBER_2  =        (SEGMENT_D|SEGMENT_E|SEGMENT_G|SEGMENT_A|SEGMENT_B);
NUMBER_3  =        (SEGMENT_A|SEGMENT_B|SEGMENT_C|SEGMENT_D|SEGMENT_G);
NUMBER_4  =        (SEGMENT_C|SEGMENT_G|SEGMENT_B|SEGMENT_F);
NUMBER_5  =        (SEGMENT_A|SEGMENT_C|SEGMENT_D|SEGMENT_F|SEGMENT_G);
NUMBER_6  =        (SEGMENT_D|SEGMENT_C|SEGMENT_E|SEGMENT_A|SEGMENT_F|SEGMENT_G);
NUMBER_7  =        (SEGMENT_C|SEGMENT_A|SEGMENT_B);
NUMBER_8  =        (SEGMENT_D|SEGMENT_E|SEGMENT_F|SEGMENT_A|SEGMENT_B|SEGMENT_C|SEGMENT_G);
NUMBER_9  =        (SEGMENT_D|SEGMENT_B|SEGMENT_G|SEGMENT_C|SEGMENT_F|SEGMENT_A);
CHARACTER_A =       (SEGMENT_B|SEGMENT_C|SEGMENT_A|SEGMENT_E|SEGMENT_F|SEGMENT_G);
CHARACTER_b =       (SEGMENT_D|SEGMENT_C|SEGMENT_G|SEGMENT_F|SEGMENT_E);
CHARACTER_P =       (SEGMENT_B|SEGMENT_E|SEGMENT_G|SEGMENT_A|SEGMENT_F);
CHARACTER_O =       NUMBER_0;
CHARACTER_PASSWORD =       SEGMENT_G;

if(boardbig){
Seg[0] = NUMBER_0;
Seg[1] = NUMBER_1;
Seg[2] = NUMBER_2;
Seg[3] = NUMBER_3;
Seg[4] = NUMBER_4;
Seg[5] = NUMBER_5;
Seg[6] = NUMBER_6;
Seg[7] = NUMBER_7;
Seg[8] = NUMBER_8;
Seg[9] = NUMBER_9;
Seg[10] = LED_OFF;
}
else{
Seg1[0] = NUMBER_0;
Seg1[1] = NUMBER_1;
Seg1[2] = NUMBER_2;
Seg1[3] = NUMBER_3;
Seg1[4] = NUMBER_4;
Seg1[5] = NUMBER_5;
Seg1[6] = NUMBER_6;
Seg1[7] = NUMBER_7;
Seg1[8] = NUMBER_8;
Seg1[9] = NUMBER_9;
Seg1[10] = LED_OFF;
}
}



///////////////////////////////////////////////////// 7SEG FUNCTION /////////////////////////////////////////////////////////////
void latch()
{
    digitalWrite(segPin.segSTCP, HIGH); digitalWrite(segPin.segSTCP, LOW);
}
void OffAll()
{
    PrintSeg(Seg[10], Seg[10], Seg1[10]);
}
void testFlash()
{
  for(int j = 0 ; j < 3 ; j++)
  {
    for(int i = 0 ; i< 4 ; i++)
    {
      OffAll();
    }
    latch();delay(300);
    for(int i = 0 ; i< 4 ; i++)
    {
      PrintSeg(Seg[0], Seg[0], Seg1[0]);
    }
    latch();delay(300);
  }
    
}
