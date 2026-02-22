#include <LiquidCrystal.h>
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);
int keyPress;       //wartosc analogowa dla przyciskow
int czujnikSygnal;  //pod analogowy port dla odczytania wartosci
// int sygnalDigital;

int licznikGluwny = 0;
int licznikKarton = 0;

int przerwaPrzycisk = 500;
int przerwaWyswietlacza = 300;
int przerwaCzyjnika = 1;

int mocSygnaluDoWywolaniaImpulsu = 900;  // sila sygnalu minimalna do zaliczenia impulsu
int mocSygnaluKoniecImpulsu = 10;       // sila sygnalu minimalna do zaliczenia impulsu
int ruznicaSygnaluTolerancja = 20;       // ruznica miedzy synalem a jego brakiem tzw tolerancja


boolean etykietaJestNaliczona = false;
boolean czySetAktywny = false;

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
  // pinMode(4, INPUT);
  digitalWrite(0, HIGH);  //dioda led zielona
  digitalWrite(2, LOW);   //dioda led czerwona
  digitalWrite(3, HIGH);  //dioda dolna
}
void loop() {
  czytajZCzujnika();

  if (milisekundyPrzyciski <= millis()) {
    przyciski();
    milisekundyPrzyciski = millis() + przerwaPrzycisk;
  }
  if (milisekundyGlowne <= millis()) {
    wyswietl();
    milisekundyGlowne = millis() + przerwaWyswietlacza;
  }
}
void czytajZCzujnika() {
  if (!etykietaJestNaliczona) {
    czujnikSygnal = analogRead(5);
    if (czujnikSygnal >= mocSygnaluDoWywolaniaImpulsu) {
      licznikGluwny++;
      licznikKarton++;
      digitalWrite(2, HIGH);  //dioda led czerwona
      digitalWrite(0, LOW);   //dioda led zielona
      etykietaJestNaliczona = true;
    }
  }
  if (etykietaJestNaliczona) {
    czujnikSygnal = analogRead(5);
    if (czujnikSygnal < mocSygnaluKoniecImpulsu) {
      digitalWrite(2, LOW);   //dioda led czerwona
      digitalWrite(0, HIGH);  //dioda led zielona
      etykietaJestNaliczona = false;
    }
  }
}


void wyswietl() {
  lcd.clear();
  lcd.setCursor(0, 0);
  if (czySetAktywny) {
    lcd.print("SET ");
  }
  lcd.print(mocSygnaluKoniecImpulsu);
  lcd.setCursor(10, 0);
  lcd.print(licznikGluwny);
  lcd.setCursor(0, 1);
  lcd.print(ruznicaSygnaluTolerancja);
  lcd.setCursor(4, 1);
  lcd.print(czujnikSygnal);
  lcd.setCursor(10, 1);
  lcd.print(licznikKarton);
}

void ustaw() {
  ruznicaSygnaluTolerancja = analogRead(4);
  ruznicaSygnaluTolerancja = map(ruznicaSygnaluTolerancja, 0, 1023, 0, 150);
  mocSygnaluDoWywolaniaImpulsu = mocSygnaluKoniecImpulsu + ruznicaSygnaluTolerancja;
  mocSygnaluKoniecImpulsu = analogRead(3);
}
void przyciski() {
  keyPress = analogRead(0);
  if (keyPress < 65) {  //set
    if (!czySetAktywny) {
      czySetAktywny = true;
    } else {
      czySetAktywny = false;
    }
  } else if (keyPress < 221) {
    licznikKarton++;
  } else if (keyPress < 395) {
    licznikKarton--;
  } else if (keyPress < 602) {
    if (czySetAktywny)
      licznikGluwny = 0;
  } else if (keyPress < 873) {
    licznikKarton = 0;
  } else {
  }
   if (czySetAktywny) {
      ustaw();
    }

}
