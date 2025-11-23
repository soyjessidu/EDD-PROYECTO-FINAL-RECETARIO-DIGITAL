#include "ingredient.hpp"

using namespace std;

Ingredient::Ingredient() {}  // constructor base

// constructor parametrizado
Ingredient::Ingredient(const string& n, const string& q, const string& u) {
  name = n;
  quantity = q;
  unit = u;  // unity = unidad de medida para los ingredientes a utilizar
}

// constructor copia
Ingredient::Ingredient(const Ingredient& I) {
  name = I.name;
  quantity = I.quantity;
  unit = I.unit;  // -> Se copia la nueva unidad
}

// Getters (metodos que son para obtener valores)
std::string Ingredient::getName() const {
  return this->name;
}

//
std::string Ingredient::getLowerName() const {
  std::string miCadena;
  std::transform(miCadena.begin(), miCadena.end(), miCadena.begin(),
                 [](unsigned char c) { return std::tolower(c); });
  return miCadena;
}

std::string Ingredient::getQuantity() const {
  return this->quantity;  // los getters hay que recordar que son para consultar
                          // el valor
}

std::string Ingredient::getUnit() const {  // -> NUEVO
  return this->unit;
}

// Setters (metodos que son para asignar valores)
void Ingredient::setName(const std::string& name) {
  this->name = name;  // recordar que los setter son para asignar
}

void Ingredient::setQuantity(const std::string& quantity) {
  this->quantity = quantity;
}

void Ingredient::setUnit(const std::string& unit) {
  this->unit = unit;
}

// aqui mi ToString convierte el objeto a una cadena de texto
string Ingredient::toString(const int& space) const {
  string result(this->name);

  for (int i = 0; i < (space - this->name.length()); i++)
    result += " ";

  result += "->";
  result += ("  " + this->quantity + " " + this->unit);

  return result;
}

// Comparadores explicitos (que es el compare o compareBy)
int Ingredient::compareByName(const Ingredient& in1,
                              const Ingredient& in2) const {
  return in1.name.compare(in2.name);
}

int Ingredient::compareByQuantity(const Ingredient& qa1,
                                  const Ingredient& qa2) const {
  return qa1.quantity.compare(qa2.quantity);
}

// comparadores implicitos (que son los que tienen operadores =, ==, <, >, etc)
bool Ingredient::operator==(const Ingredient& i) const {
  return this->getLowerName() == i.getLowerName();
}

bool Ingredient::operator<(const Ingredient& i) const {
  return DataInput::toLower(this->name) < DataInput::toLower(i.name);
}

bool Ingredient::operator>(const Ingredient& i) const {
  return DataInput::toLower(this->name) > DataInput::toLower(i.name);
}

bool Ingredient::operator<=(const Ingredient& i) const {
  return DataInput::toLower(this->name) <= DataInput::toLower(i.name);
}

bool Ingredient::operator>=(const Ingredient& i) const {
  return DataInput::toLower(this->name) >= DataInput::toLower(i.name);
}

bool Ingredient::operator!=(const Ingredient& i) const {
  return DataInput::toLower(this->name) != DataInput::toLower(i.name);
}

nlohmann::json Ingredient::toJson() const {
  nlohmann::json js{
      {"name", this->name},
      {"quantity", this->quantity},
      {"unit", this->unit},
  };
  return js;
}

void Ingredient::fromJson(const nlohmann::json& js) {
  this->name = js.at("name").get<string>();
  this->quantity = js.at("quantity").get<string>();
  this->unit = js.at("unit").get<string>();
}
