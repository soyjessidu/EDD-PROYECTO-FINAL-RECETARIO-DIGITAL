#ifndef __NAME_HPP__
#define __NAME_HPP__

#include <iostream>
#include <sstream>
#include <string>

#include "../lib/json.hpp"
#include "datainput.hpp"

class Name {
 private:
  std::string first;  // (Primer nombre)
  std::string last;   // (Apellido)

 public:
  // constructores
  Name();                                        // base
  Name(const Name&);                             // copia
  Name(const std::string&, const std::string&);  // parametrizado

  // GETTERS (metodos que son para obtener los valores de los atributos)
  std::string getFirst() const;
  std::string getLast() const;

  // mi toString es el metodo que me permitira convertir el objeto a una cadena
  // de texto
  std::string toString() const;

  // SETTERS (metodos que son para asignar nuevos valores a los atributos)
  void setFirst(const std::string&);
  void setLast(const std::string&);

  // ASIGNACION (Sobrecarga del operador de asignación =)
  Name& operator=(const Name&);

  // COMPARADORES EXPLICITOS (metodos que me sirven para comparar dos objetos)
  int compareTo(
      const Name&) const;  // COMPARAR CON (Compara este objeto con otro)
  static int compare(const Name&,
                     const Name&);  // COMPARAR (Compara dos objetos externos)

  // OPERADORES DE FLUJO (Para usar con cin >> y cout <<)
  friend std::istream& operator>>(
      std::istream&,
      Name&);  // ENTRADA (Para leer desde un flujo como cin o un archivo)
  friend std::ostream& operator<<(
      std::ostream&,
      const Name&);  // SALIDA (Para escribir en un flujo como cout o un
                     // archivo)
  // serializacion y deserializacion JSON
  nlohmann::json toJson() const;
  void fromJson(const nlohmann::json&);
};

#endif  // __NAME_HPP__