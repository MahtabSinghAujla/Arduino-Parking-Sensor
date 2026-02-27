const int bzr=13;
const int btn=7;

const int trig1=10;
const int echo1=9;

bool iPr=false;

const int pot=A0;

void setup() {
  pinMode(bzr,OUTPUT);
  pinMode(btn,INPUT);
  pinMode(trig1, OUTPUT);
  pinMode(echo1, INPUT);
  pinMode(pot,INPUT);
  Serial.begin(9600);
}

void loop() {
  int potVal=analogRead(pot);
  potVal=map(potVal,0,1023,2,200);
  Serial.print("pot:");
  Serial.print(potVal);

  long duration1, cm1;
  
  digitalWrite(trig1, LOW);
  delayMicroseconds(2);
  digitalWrite(trig1, HIGH);
  delayMicroseconds(5);
  digitalWrite(trig1, LOW);
	
  duration1 = pulseIn(echo1, HIGH);

  cm1=ms2cm(duration1);
  Serial.print(", cm:");
  Serial.print(cm1);
  
  Serial.print(", pressed:");
  if (digitalRead(btn)==HIGH) {
    if (!iPr) {
      iPr=true;
      Serial.print("y");
    } else if (iPr) {
      iPr=false;
      Serial.print("n");
    }
    delay(250);
  }
  Serial.print(iPr);

  Serial.print(", |");
  if (iPr) {
    if (cm1<=potVal) {
      tone(bzr,1000);
      Serial.print("B");
      delay(50);
      noTone(bzr);
      int dl=map(cm1,2,potVal,50,2500);
      Serial.print(dl);
      Serial.print("ms");
      delay(dl);
    } else {
      noTone(bzr);
      Serial.print("Dis");
    }
  } else {
    noTone(bzr);
    Serial.print("N");
  }
  Serial.println(' ');
}

long ms2cm(long microseconds){
  return microseconds/29/2;
}
