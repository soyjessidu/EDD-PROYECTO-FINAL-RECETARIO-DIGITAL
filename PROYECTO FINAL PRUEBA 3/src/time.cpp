#include "time.hpp"

using namespace std;
using namespace chrono;

#include "../lib/json.hpp"

Time::Time() {
  // este constructor por defecto, es el que nos inicializa con la hora actual
  // del sistema
  system_clock::time_point today(system_clock::now());
  time_t tt(system_clock::to_time_t(today));
  struct tm* timeinfo(localtime(&tt));

  this->hour = timeinfo->tm_hour;
  this->minute = timeinfo->tm_min;
}

Time::Time(const Time& t) : hour(t.hour), minute(t.minute) {}

Time::Time(const int& h, const int& m)
    : Time() {  // aqui primero llama al constructor por defecto primero
  if (this->isValid(h, m)) {  // y solo si la hora es valida, la actualiza
    this->hour = h;
    this->minute = m;
  }
}

// metodos privados
int Time::toInt() const {
  return this->hour * 100 + this->minute;
}

bool Time::isValid(const int& h, const int& m) const {
  return h >= 0 and h < 24 and m >= 0 and m < 60;
}

// Getters
int Time::getHour() const {
  return this->hour;
}

int Time::getMinute() const {
  return this->minute;
}

// mi ToString
string Time::toString() const {
  char myTime[7];

  // aqui damos el formato a la hora como "HH:MM" (ejemplo: "08:05")
  sprintf(myTime, "%02i:%02i", this->hour, this->minute);
  return myTime;
}

// Setters
void Time::setHour(const int& h) {
  if (this->isValid(h, 0)) {  // isValid es para validar la hora
    this->hour = h;
  }
}

void Time::setMinute(const int& m) {
  if (this->isValid(0, m)) {  // isValid para validar el minuto
    this->minute = m;
  }
}

// operadores
Time& Time::operator=(const Time& other) {
  this->hour = other.hour;
  this->minute = other.minute;

  return *this;
}

bool Time::operator==(const Time& other) const {
  return this->toInt() == other.toInt();
}

bool Time::operator!=(const Time& other) const {
  return !(*this == other);
}

bool Time::operator<(const Time& other) const {
  return this->toInt() < other.toInt();
}

bool Time::operator<=(const Time& other) const {
  return *this < other or *this == other;
}

bool Time::operator>(const Time& other) const {
  return !(*this <= other);
}

bool Time::operator>=(const Time& other) const {
  return !(*this < other);
}

// Comparadores explicitos
int Time::compareTo(const Time& t) const {
  return this->toInt() - t.toInt();
}

int Time::compare(const Time& a, const Time& b) {
  return a.toInt() - b.toInt();
}

nlohmann::json Time::toJson() const{
  nlohmann::json js{
    {"hour", this->hour},
    {"minute", this->minute},
  };

  return js;
}

void Time::fromJson(const nlohmann::json& js){
  this->hour = js.at("hour").get<int>();
  this->minute = js.at("minute").get<int>();
}


// OPERADORES DE FLUJO
istream& operator>>(istream& is, Time& t) {
  string myStr;

  // Utilizare * como delimitador para la lectura de archivos/flujos
  getline(is, myStr, '*');
  t.hour = stoi(myStr);
  getline(is, myStr, '*');
  t.minute = stoi(myStr);

  return is;
}

ostream& operator<<(ostream& os, const Time& t) {
  // Delimitador * como separador para la escritura en archivos/flujos
  os << t.hour << "*";
  os << t.minute;

  return os;
}
