
char c; // serial data comes in one bit at a time

void setup() {
  Serial.begin(9600); // setting baud rate
}

void loop() {
  if (Serial.available() > 0) {   // is there data queued up, waiting to be read?
    c = Serial.read();
    Serial.print("I received: ");
    if((int)c == 10){
      Serial.print("\\n");    // double backslash because the first one is telling to ignore the second one as an actual command
    }
    else if((int)c == 13){
      Serial.print("\\r");
    }
    else{
      Serial.print(c); 
    }
    Serial.print(" ");
    Serial.println(c,DEC);
  }
}
