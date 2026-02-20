#include <LiquidCrystal.h>
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);
int keyPress;       //wartosc analogowa dla przyciskow
int czujnikSygnal;  //pod analogowy port dla odczytania wartosci
int sygnalDigital;


int licznikGluwny = 0;
int licznikKarton = 0;

int przerwaPrzycisk = 350;
int przerwaWyswietlacza = 10;
int przerwaCzyjnika = 1;

int mocSygnaluDoWywolaniaImpulsu = 246;  // sila sygnalu minimalna do zaliczenia impulsu
int mocSygnaluKoniecImpulsu = 242;       // sila sygnalu minimalna do zaliczenia impulsu


boolean etykietaJestNaliczona = false;


unsigned long milisekundyGlowne;
unsigned long milisekundyCzujnik;
unsigned long milisekundyPrzyciski;


void setup() {
  lcd.begin(16, 2);

  //lcd.clear();

  milisekundyGlowne = millis();
  milisekundyPrzyciski = millis();
  milisekundyCzujnik = millis();

  pinMode(0, OUTPUT);
  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);





  digitalWrite(0, HIGH);  //dioda led zielona
  digitalWrite(2, LOW);   //dioda led czerwona
}
void loop() {
  digitalWrite(3, HIGH);  //dioda dolna

  if (milisekundyPrzyciski <= millis()) {
    keyPress = analogRead(0);
    if (keyPress < 65) {  //set
 
    } else if (keyPress < 221) {
      licznikKarton++;
    } else if (keyPress < 395) {
      licznikKarton--;
    } else if (keyPress < 602) {
      licznikGluwny = 0;
    } else if (keyPress < 873) {
      licznikKarton = 0;
    } 
    else if (keyPress <1023) {
     
    } else {
      Serial.println(keyPress);
    }
    milisekundyPrzyciski = millis() + przerwaPrzycisk;
  }
  if (milisekundyGlowne <= millis()) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(mocSygnaluKoniecImpulsu);
    lcd.setCursor(10, 0);
    lcd.print(licznikGluwny);
    lcd.setCursor(0, 1);
    lcd.print(mocSygnaluDoWywolaniaImpulsu);
    lcd.setCursor(4, 1);
    lcd.print(czujnikSygnal);
    lcd.setCursor(10, 1);
    lcd.print(licznikKarton);
    milisekundyGlowne = millis() + przerwaWyswietlacza;
  }

  czujnikSygnal = analogRead(5);
  //sygnalDigital=digitalRead(6);

  if (czujnikSygnal > mocSygnaluDoWywolaniaImpulsu && !etykietaJestNaliczona) {
    licznikGluwny++;
    licznikKarton++;
    etykietaJestNaliczona = true;
    digitalWrite(2, HIGH);  //dioda led czerwona
    digitalWrite(0, LOW);   //dioda led zielona
  }
  if (czujnikSygnal < mocSygnaluKoniecImpulsu && etykietaJestNaliczona) {
    etykietaJestNaliczona = false;
    digitalWrite(2, LOW);   //dioda led czerwona
    digitalWrite(0, HIGH);  //dioda led zielona
  }
}
