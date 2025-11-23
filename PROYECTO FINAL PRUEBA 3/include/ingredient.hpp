#ifndef __INGREDIENT_HPP__
#define __INGREDIENT_HPP__

#include <string>

#include "../lib/json.hpp"
#include "datainput.hpp"

class Ingredient {
 private:
  std::string name;
  std::string quantity;  // quantity: cantidad
  std::string
      unit;  // medida/unidad que tendra mi ingrediente (gr, ml, pza, etc.)

 public:
  Ingredient();  // Constructor base
  Ingredient(const std::string& name,
             const std::string& quantity,
             const std::string& unit);  // Constructor parametrizado
  Ingredient(const Ingredient&);        // Constructor copia

  // Getters (metodos que son para obtener valores)
  std::string getName() const;
  std::string getLowerName() const;
  std::string getQuantity() const;
  std::string getUnit() const;

  // Setters (metodos que son para asignar valores)
  // por buena practica no llevan const por fuera, ya que son los unicos
  // metodos que permiten modificar el objeto
  void setName(const std::string&
                   name);  // este metodo hace referencia constante al nombre
  void setQuantity(const std::string& quantity);  // este metodo hace referencia
                                                  // constante a la cantidad
  void setUnit(const std::string&
                   unit);  // este metodo hace referencia constante a la unidad

  // comparadores explicitos (son las funciones que me permiten comparar dos
  // objetos)
  int compareByName(const Ingredient&, const Ingredient&) const;
  int compareByQuantity(const Ingredient&, const Ingredient&) const;

  // comparadores implicitos (son los de sobrecarga de operadores <, >, ==,
  // etc.)
  bool operator==(const Ingredient& i) const;
  bool operator<(const Ingredient&) const;
  bool operator>(const Ingredient&) const;
  bool operator<=(const Ingredient&) const;
  bool operator>=(const Ingredient&) const;
  bool operator!=(const Ingredient&) const;

  std::string toString(const int& = 16) const;


  // serializacion y deserealizacion con json
  nlohmann::json toJson() const;
  void fromJson(const nlohmann::json&);
};

#endif  // __INGREDIENT_HPP__