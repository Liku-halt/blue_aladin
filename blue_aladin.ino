#include <BluetoothSerial.h>

BluetoothSerial aladin_1;
int nutral=1505;
#include <ESP32Servo.h>
//motors
Servo ser1;
Servo ser2;
#include <Ticker.h>
Ticker ser1_ti;
Ticker ser2_ti;
int step_r=0;
volatile float pulse_r=1500.0;
volatile float pulse_l=1500.0;
float update_time;
int yval;
int xval;
int left;
int right;




int x,y; 
void setup(){
  Serial.begin(115200);
  pinMode(13,OUTPUT);
  pinMode(14,OUTPUT);
  //ser1_ti.attach_ms(20,run_pulse_r);
  //ser2_ti.attach_ms(20,run_pulse_l);
  ser1.attach(13);
  ser2.attach(14);

  aladin_1.begin("aladin_1");
  pinMode(2,OUTPUT);
    while(aladin_1.hasClient() ==0){
    Serial.println("waiting for a device to be connected");
    delay(10);
  }
  delay(200);
}

void loop() {
  
  communication();
  motor_drive();
  //run_pulse_r();
  //run_pulse_l();
  ser1.writeMicroseconds(right);
  ser2.writeMicroseconds(left);
  Serial.println(xval);

}

void decoding(String encripted ){
  int search_index = encripted.indexOf("&");
  if(search_index!=-1){
    x = encripted.substring(0,search_index ).toInt();
    x= constrain(x,-100,100);
    int search_index_2 =encripted.indexOf("\n",search_index);
    if(search_index_2==-1)search_index_2= encripted.length();
    y = encripted.substring(search_index + 1,search_index_2).toInt();
    y= constrain(y,-100,100);
  }else{
    Serial.println("error connecting");
  }
}

void communication(){
  bool conf = aladin_1.hasClient();
  if(conf==1){
    String sandesh= aladin_1.readStringUntil('\n');
    if(sandesh.length()>0){
      decoding(sandesh);
    }
    digitalWrite(2,1);
    delay(20);
  }else{
    Serial.println("waitin for kabutar");
    x=0;
    y=0;
    digitalWrite(2,0);
    delay(100);
  }
}
void motor_drive(){
   yval=map(y,-100,100,-200,200);
   xval=map(x,-100,100,200,-200);



   right=constrain(nutral+yval+xval,500,2500);
   left= constrain(nutral+yval-xval,500,2500);

}
void run_pulse_r(){
  digitalWrite(13,1);
  delayMicroseconds(right);
  digitalWrite(13,0);
  delayMicroseconds(20000-right);
  
 
}
void run_pulse_l(){
  digitalWrite(14,1);
  delayMicroseconds(left);
  digitalWrite(14,0);
  delayMicroseconds(20000-left);
}
