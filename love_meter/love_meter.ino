const int sensorPin = A0;
float baseLineTemp;


float lowLove;
float mediumLove;
float highLove;

void setup() {
  Serial.begin(9600); // 9600 is speed of communication i.e 9600 bits per sec

  float sumTemp = 0;
  const int noOfSamples = 50;

  for (int i =0; i < noOfSamples; i++) {
    int sensorVal = analogRead(sensorPin);
    float voltage = (sensorVal /1024.0 ) * 5.0;
    sumTemp += (voltage - 0.5 )* 100.0;  // TMP36 formula
    delay(50);
  }

  baseLineTemp = sumTemp / noOfSamples;

  lowLove    = baseLineTemp + 1.5;
  mediumLove = baseLineTemp + 2.0;
  highLove   = baseLineTemp + 2.5;

  Serial.print("Baseline temperature: ");
  Serial.println(baseLineTemp);

  for(int pinNumber = 2; pinNumber < 5; pinNumber ++) {
    pinMode(pinNumber, OUTPUT);
    digitalWrite(pinNumber, LOW);
  }

}

void loop() {
  int sensorVal = analogRead(sensorPin);
  float voltage = (sensorVal/1024.0)*5.0;
  float temperature = (voltage - 0.5 ) * 100;

  if (temperature < lowLove) {
    digitalWrite(2, LOW);
    digitalWrite(3, LOW);
    digitalWrite(4, LOW);
  }

  if (temperature > lowLove && temperature < mediumLove) {
        digitalWrite(2, LOW);
        digitalWrite(3, LOW);
        digitalWrite(4, HIGH);
  }

  if (temperature > mediumLove && temperature < highLove) {
      digitalWrite(2, LOW);
      digitalWrite(3, HIGH);
      digitalWrite(4, HIGH);
  }

  if (temperature > highLove) {
    digitalWrite(2, HIGH);
    digitalWrite(3, HIGH);
    digitalWrite(4, HIGH);
  }

  delay(1);
}