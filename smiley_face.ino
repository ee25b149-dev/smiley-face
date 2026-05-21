#include <SPI.h>

#define din 23
#define clk 18
#define cs 5

byte smiley1[8] = {
  B01111110,
  B10000001,
  B11100111, 
  B11100111,
  B10000001,
  B11000011,
  B10111101,
  B01111110, 
};

byte smiley2[8] = {
  B01111110,
  B10000001,
  B10000001, 
  B11100111,
  B10000001,
  B11000011,
  B10111101,
  B01111110, 
};

void senddata(byte address,byte row){
  digitalWrite(cs,LOW);
  SPI.transfer(address);
  SPI.transfer(row);
  digitalWrite(cs, HIGH);
}

void display(byte image[8]){

  for(int i = 0;i<8;i++){
    senddata(i+1, image[i]);
  }

}

void clearMatrix() {

  for(int i = 1; i <= 8; i++) {

    senddata(i, 0x00);

  }

}

void setup() {
  Serial.begin(115200);
  Serial.print("smiley face");

    pinMode(cs,OUTPUT);
  digitalWrite(cs, HIGH);

  SPI.begin(18, -1, 23, 5);

  senddata(0x0C, 0x01);
  senddata(0x09, 0x00);
  senddata(0x0A, 0x08);
  senddata(0x0B, 0x07);
  senddata(0x0F, 0x00);
  clearMatrix();

}

void loop() {

  display(smiley1);
  delay(500);

  display(smiley2);
  delay(500);

}
