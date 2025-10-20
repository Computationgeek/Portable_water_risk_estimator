 const int TDS_PIN = 26; //This Line assigns the GPIO26 of Raspberry Pi Pico which is ADC0 channel

 float tdsvalue = 0.0; // These two lines intialise two variables to store the intial value statting as 0 so garbage value is not used // 
 float voltage = 0.0;


 void setup(){

  Serial.begin(115200); //line initialize the serial monitor with baud rate of 115200
  analogReadResolution(12); // This line sets the ADC resolution to 12-Bit
  delay(1000); //delay for stabilisation
  }

  void loop(){

  int analogValue = analogRead(TDS_PIN); //line reads the raw analog voltage ADC value of (0-4096)
  voltage = analogValue * (3.3/ 4095.0); // Thi line is very crucial becuase this line converts the 3.3V ADC Vref of pico into maximum given ouput by sensor which is 2.3V as AO

  // Convert voltage to TDS ppm with a simple approximation formula
  // This is a typical polynomial conversion used for DFRobot sensor
  tdsvalue = (133.42 * voltage * voltage * voltage) 
           - (255.86 * voltage * voltage) 
           + (857.39 * voltage);

delay(2000);
Serial.println(" ");
Serial.print("Voltage: ");
Serial.println(voltage, 3);
Serial.print("TDS: ");
Serial.print(tdsvalue, 0);
Serial.println(" ppm");

delay(2000);

}