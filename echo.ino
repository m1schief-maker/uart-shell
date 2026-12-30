using namespace std;
#include <array>
char c; // serial data comes in one bit at a time
const int max_len = 64;
char cmd[max_len];
int len_cmd = 0;
bool overFlow = false;

void setup() {
  Serial.begin(9600); // setting baud rate
}

void loop() {
  if (Serial.available() > 0) {   // is there data queued up, waiting to be read?
    c = Serial.read();
    int informer = 1;

    if((int)c == 10 && overFlow == false)  informer = 0;
    else if((int)c == 13 && overFlow == false) informer = 0;
    else{
      if(len_cmd<max_len-1){
        cmd[len_cmd] = c;
        len_cmd++; 
        if((int)c == 10 || (int)c == 13){
          len_cmd = 0;
          overFlow = false;
        }
      }
      else if(len_cmd == max_len-1 && ((int)c == 10 || (int)c == 13)){
        len_cmd = 0;
        overFlow = false;
      }
      else{
        if(overFlow == false) Serial.println("Unacceptable! Your command is too long.");
        len_cmd = 0;
        overFlow = true;
      }
    }
    if(informer == 0){
      cmd[len_cmd] = '\0';
      Serial.print("Got: ");
      for(int i=0;i<len_cmd;i++){
        Serial.print(cmd[i]);
      }
      Serial.println();
      len_cmd = 0;
    }
  }
}
