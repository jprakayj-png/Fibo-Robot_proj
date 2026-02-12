#define DirectionPin 4
 
#define BaudRate 115200
 
float wheelR = 2.4 ;
 
float d = 5 ; //เส้นผ่านศูนย์กลาง
 
float pi = 3.14159;
 
float tm= 5000.0;
 
float tm2= 5000.0;
 
float k = 0.76; // ค่าความคลาดเคลื่อน
 
float calcRPM(float D){
 
  return (D * 60000.0 * 0.76) / (pi * d * tm);
 
} //
 
float RPMcalcARC(float angleDeg, float radius, float time) {
  return (angleDeg * radius * 60) / (360 * wheelR * time);
}
 
//float inner = (180*11*60000) / (wheelR*tm*360) ;
//float outer = (180*27*60000) / (wheelR*tm2*360) ;
 
void setup() {
 
  Serial.begin(115200);
 
  Motor.begin(BaudRate, DirectionPin, &Serial2);  
 
  delay(5000);
 
  forward(59.0);  // เดินหน้าไป 59 ซม.  1
 
  delay(500);
 
  right(26.5); // ถอยหลังหมุนซ้าย 90 องศา
 
  delay(500);
 
  backward(45.0);  // ถอยเข้าไปจอดในสถานีบริการที่ 1 เป็นระยะ 45 ซม
 
  delay(500);
 
  forward(46.0); // ออกจากสถานีบริการที่ 1 เป็นระยะ 46 ซม.
 
  delay(500);
 
  left(26.5);  // เดินหน้าหมุนขวา 90 องศา กลับมายังจุดเตรียมความพร้อม
 
  delay(500);
 
  forward(26.0);  // เดินหน้าไปยังจุดเตรียมความพร้อมที่ 2 เป็นระยะ 26 ซม.
 
  delay(500);
 
  right3(13); // หมุนขวา 90 องศาโดยใช้ล้อ 2 ล้อในการหมุน
 
  delay(500); // รอเครื่องตรวจจับ ส่งเสียงออกมา
 
  left3(13); // หมุนซ้าย 90 องศาโดยใช้ 2 ล้อในการหมุน
 
  delay(500);
 
  backward(14.0); // ถอยหลังออกมาเป็นระะ 14 ซม. กลับมาอยู่ในช่วงจุดเตรียมพร้อม
 
  delay(500);
 
  right(27); // ถอยหลังหมุนซ้าย 90 องศา
 
  delay(500);
 
  forward(48.0); // เดินหน้าไปเป็นระยะ 48 ซม.
 
  delay(500);
 
  right3(15.5); // หมุนขวา 90 องศา เพื่อเตรียมเคลื่อนที่ครึ่งวงกลม
 
  delay(500);
 
  turnARK(19,129,8) ; // เคลื่อนที่ในรูปครึ่งวงกลมที่มีรัศมี 19 ซม.
 
  delay(500) ;
 
  forward(20.0); // เคลื่อนที่ไปข้างหน้า 20 ซม.
 
  delay(500);
 
  left3(9); // หมุนซ้าย 60 องศาผ่านการใช้ 2 ล้อในการหมุน
 
  delay(500);
 
  forward(35.0); // เดินหน้า 35 ซม. เป็นอันสิ้นสุดการเดินทาง
}
 
// 1 = Left | 2 = Right
 
void stop(){
 
  Motor.turnWheel(1,LEFT,0);
 
  Motor.turnWheel(2,RIGHT,0);
 
}
 
 
void forward(float D){
 
  float rpm = calcRPM(D);
 
  Motor.turnWheel(1, LEFT, rpm);
 
  Motor.turnWheel(2, RIGHT, rpm);
 
  delay(tm);
 
  stop();
 
}
 
void backward(float D){
 
  float rpm = calcRPM(D);
 
  Motor.turnWheel(1, RIGHT, rpm);
 
  Motor.turnWheel(2, LEFT, rpm);
 
  delay(tm);
 
  stop();
 
}
 
void left(float D){
 
  float rpm = calcRPM(D);
 
  Motor.turnWheel(1, LEFT, rpm);
 
  Motor.turnWheel(2, LEFT,0);
 
  delay(tm);
 
  stop();
 
}
 
void left2(float D){
 
  float rpm = calcRPM(D);
 
  Motor.turnWheel(1, RIGHT, rpm);
 
  Motor.turnWheel(2, LEFT, 0);
 
  delay(tm);
 
  stop();
 
}
 
void left3(float D){ // หมุนซ้าย 2 ล้อ
  float rpm = calcRPM(D);
 
  Motor.turnWheel(1, RIGHT, rpm);
 
  Motor.turnWheel(2, RIGHT, rpm);
 
  delay(tm);
 
  stop();
 
}
 
void right(float D){
 
  float rpm = calcRPM(D);
 
  Motor.turnWheel(1, RIGHT, rpm);
 
  Motor.turnWheel(2, RIGHT, 0);
 
  delay(tm);
 
  stop();
 
}
 
void right3(float D){ // หมุนขวา 2 ล้อ
 
  float rpm = calcRPM(D);
 
  Motor.turnWheel(1, LEFT, rpm);
 
  Motor.turnWheel(2, LEFT, rpm);
 
  delay(tm);
 
  stop();
 
 }
 
void turnARK(float radius, float angleDegrees, float timeSecs){
  float radius1 = radius - 8.5;
  float radius2 = radius + 8.5;
 
  unsigned long timeDelay = (unsigned long)(timeSecs * 1000.0);
 
  float RPM_1 = RPMcalcARC(angleDegrees,radius1,timeSecs);
  float RPM_2 = RPMcalcARC(angleDegrees,radius2,timeSecs);
 
  Motor.turnWheel(1,LEFT,RPM_1);
  Motor.turnWheel(2,RIGHT,RPM_2);
  delay(timeDelay);
  Motor.turnWheel(1,LEFT,0);
  Motor.turnWheel(2,RIGHT,0);
 
}
 
void loop(){
 
}
 
