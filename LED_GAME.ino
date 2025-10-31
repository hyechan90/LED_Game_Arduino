#define F_CPU 16000000L
#include <avr/io.h>
#include <util/delay.h>

void Gameinit();
void RandomLED();
int CheckButton();
void StartGame();
void GameOver();
void TurnLED();
int LevelControl();
void GameWin();

int randomNum, Success, win = 0, life = -1, level = 0;

int main(){
  init();
  Serial.begin(9600);
  Gameinit();
  while(1){
    if((PIND & 0x80) && (PIND & 0x40) && (PIND & 0x20)){
      life = 3;
      Serial.println("새 게임 시작");
      tone(10, 987, 100);
      _delay_ms(100);
      tone(10, 1318, 100);
      _delay_ms(200);
      _delay_ms(1000);
    }
    if(level == 11){
      GameWin();
    }
    if(life > 0){
      StartGame();
      TurnLED();
    }else if(life == 0){
      GameOver();
      }
  }
  return 0;
}

void Gameinit(){
  DDRB |= _BV(PB5);
  DDRB |= _BV(PB4);
  DDRB |= _BV(PB3);
  //DDRB |= _BV(PB2);

  DDRD &= ~(0xE0);
}

void RandomLED(){
    switch (randomNum) {
    case 0:
      PORTB |= _BV(PB5);
      break;
    case 1:
      PORTB |= _BV(PB4);
      break;
    case 2:
      PORTB |= _BV(PB3);
      break;
    }
}

int CheckButton(){
  switch (randomNum) {
  case 0:
    if((PIND >> PD5) == 1) return 1;
    else if((PIND >> PD7) == 1 || (PIND >> PD6) == 1) return -1;
    else return 0;
  case 1:
    if((PIND >> PD6) == 1) return 1;
    else if((PIND >> PD7) == 1 || (PIND >> PD5) == 1) return -1;
    else return 0;
  case 2:
    if((PIND >> PD7) == 1) return 1;
    else if((PIND >> PD6) == 1 || (PIND >> PD5) == 1) return -1;
    else return 0;
  }
}

void GameOver(){
  life = -1;
  level = 0;
  win = 0;
  tone(10, 195, 250);
  _delay_ms(250);
  tone(10, 195, 250);
   _delay_ms(250);
  tone(10, 195, 250);
   _delay_ms(250);
  tone(10, 155, 500);
  for(int i = 0; i < 3; i++){
    TurnLED();
  }
  PORTB = 0x00;
}

void StartGame(){
  randomNum = random(0,3);
  RandomLED();
  int time = LevelControl();
  for (int i = 0; i < time; i++) {
    Success = CheckButton();
     if(Success == 1){
      tone(10, 987, 100);
      _delay_ms(100);
      tone(10, 1318, 100);
      _delay_ms(200);
      Serial.println("성공!");
       win++;
       break;
    }else if(Success == -1){
      Serial.println("실패!");
      tone(10, 396, 200);
      _delay_ms(200);
       life--;
      break;
    }
    _delay_ms(5);
  }
  if(Success == 0){
    tone(10, 493, 200);
    _delay_ms(200);
    Serial.println("너무 느림!");
    life--;
  }
  if(win >= 5){
    tone(10, 783, 100);
      _delay_ms(100);
    tone(10, 1046, 100);
    _delay_ms(100);
    tone(10, 1318, 100);
      _delay_ms(100);
    tone(10, 1567, 100);
    _delay_ms(100);
    tone(10, 2093, 100);
    _delay_ms(100);
    tone(10, 2637, 100);
    _delay_ms(100);
    tone(10, 3135, 300);
      _delay_ms(300);
    level++;
    win = 0;
    life = 3;
    Serial.println(level);
    TurnLED();
  }
}

void TurnLED(){
  PORTB = 0x38;
  _delay_ms(500);
  PORTB = 0x00;
  _delay_ms(500);
}

int LevelControl(){
  switch(level){
    case 0: return 200;
    case 1: return 180;
    case 2: return 170;
    case 3: return 160;
    case 4: return 150;
    case 5: return 140;
    case 6: return 133;
    case 7: return 127;
    case 8: return 120;
    case 9: return 110;
    case 10: return 100;
  }
}

void GameWin(){
  life = -1;
  level = 0;
  win = 0;
  tone(10, 783, 300);
      _delay_ms(300);
    tone(10, 1046, 300);
    _delay_ms(300);
    tone(10, 1318, 300);
      _delay_ms(300);
    tone(10, 1567, 300);
    _delay_ms(300);
    tone(10, 2093, 300);
    _delay_ms(300);
    tone(10, 2637, 300);
    _delay_ms(300);
    tone(10, 3135, 600);
      _delay_ms(600);
    TurnLED();
}