#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // Endereço I2C, 16 colunas, 2 linhas

#define buzzer 8
#define led 13

int level = 0;
int levelAnt = -1;



unsigned long temp = 0;
unsigned long tempAnt = 0;

unsigned long leitura=0;

bool estado = false;

void setup() {
    
    Serial.begin(9600);
    
    lcd.init();
    lcd.backlight();
    lcd.clear();

    pinMode(buzzer, OUTPUT);
    pinMode(led, OUTPUT);
}

void loop() {
    // Leitura e conversão para porcentagem
    
    int soma=0;
     
    if(millis()-leitura>=200){
        
       leitura=millis();
    
       for(int i=0; i<5; i++){
        
           soma+=analogRead(A0);
           delay(10);
        
       }
        
       level=soma/5;
       level=map(level, 0, 1023, 0, 100);
        level*=1.47;
        
       Serial.println(level);
        
   }     
    
    // Atualiza display apenas quando valor muda
    if (level != levelAnt) {
        
        levelAnt = level;
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Level: ");
        lcd.print(level);
        lcd.print("%");
    }

    // Aciona alerta se acima de 80%
    if (level >= 80) {
        Aviso();
    } else {
        digitalWrite(buzzer, LOW);
        digitalWrite(led, LOW);
    }
}

void Aviso() {
    temp = millis();
    if (temp - tempAnt >= 500) { // Pisca a cada 500ms
        tempAnt = millis();
        estado = !estado;
        digitalWrite(buzzer, estado ? HIGH : LOW);
        digitalWrite(led, estado ? HIGH : LOW);
    }
}