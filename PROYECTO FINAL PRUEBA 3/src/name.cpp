#include "name.hpp"
using namespace std;

// CONSTRUCTORES
Name::Name() {}  // base

Name::Name(const Name& other)
    : last(other.last), first(other.first) {}  // copia

Name::Name(const string& l, const string& f)
    : last(l), first(f) {}  // parametrizado

// GETTERS
string Name::getLast() const {
  return this->last;
}

string Name::getFirst() const {
  return this->first;
}

// TO STRING
string Name::toString() const {
  return this->last + ", " + this->first;
}

// SETTERS
void Name::setLast(const string& l) {
  this->last = l;
}

void Name::setFirst(const string& f) {
  this->first = f;
}

// ASIGNACION
Name& Name::operator=(const Name& other) {
  this->last = other.last;
  this->first = other.first;

  return *this;
}

// COMPARADORES EXPLICITOS
int Name::compareTo(const Name& n) const {  // COMPARAR CON
  return DataInput::toLower(this->last).compare(DataInput::toLower(n.last));
}

int Name::compare(const Name& a, const Name& b) {  // COMPARAR
  return DataInput::toLower(a.last).compare(DataInput::toLower(b.last));
}

// CONVERSOR (serializacion y deserealizacion con json)

// OPERADORES DE FLUJO
istream& operator>>(istream& is, Name& n) {  // ENTRADA
  // use un asterisco como separador para la lectura de archivos/flujos
  getline(is, n.last, '*');
  getline(is, n.first, '*');

  return is;
}

ostream& operator<<(ostream& os, const Name& n) {  // SALIDA
  // use un asterisco como separador para la escritura en archivos/flujos
  os << n.first << '*';
  os << n.last;

  return os;
}

//JSON
nlohmann::json Name::toJson() const{
  nlohmann::json js{
    {"last", this->last},
    {"first", this->first},
  };

  return js;
}

void Name::fromJson(const nlohmann::json& js){
  this->last = js.at("last").get<string>();
  this->first = js.at("first").get<string>();
}