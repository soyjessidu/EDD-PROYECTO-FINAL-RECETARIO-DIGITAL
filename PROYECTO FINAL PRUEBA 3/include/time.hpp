#ifndef __TIME_HPP__
#define __TIME_HPP__

#include <chrono>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>

#include "../lib/json.hpp"

class Time {
 private:
  int hour;
  int minute;

  // metodos que hare privados
  int toInt() const;  // Convierte la hora a un entero, como por ejemplo 10:30 a
                      // 1030, para asi facilitar mis comparaciones
  bool isValid(const int&, const int&)
      const;  // EsValido sera para ver si una hora y minuto son validos

 public:
  // mis constructores seran lo que me permitira crear los objetos de la clase
  Time();  // Constructor por defecto (este es el que va a tomar  la hora actual
           // del sistema)
  Time(const Time&);             // Constructor copia
  Time(const int&, const int&);  // Constructor parametrizado

  // GETTERS (mis metodos que son para obtener los valores de los atributos)
  int getHour() const;
  int getMinute() const;

  // TO STRING que me permitira convertir el objeto a una cadena de texto con
  // formato HH:MM
  std::string toString() const;

  // SETTERS (mis metodos el cual me permitiran asignar nuevos valores a mis
  // atributos
  void setHour(const int&);
  void setMinute(const int&);

  // OPERADORES (el cual se le denomina sobrecarga de operadores de comparacion
  // y asignacion)
  Time& operator=(const Time&);
  bool operator==(const Time&) const;
  bool operator!=(const Time&) const;
  bool operator<(const Time&) const;
  bool operator<=(const Time&) const;
  bool operator>(const Time&) const;
  bool operator>=(const Time&) const;

  // COMPARADORES EXPLICITOS (estos me permiten o tienen la funcion para
  // comparar dos objetos)
  int compareTo(
      const Time&) const;  // COMPARAR CON (Compara este objeto con otro)
  static int compare(const Time&,
                     const Time&);  // COMPARAR (Compara dos objetos externos)

  // Operadores de flujo (esto para usar con cin >> y cout <<)
  friend std::istream& operator>>(std::istream&, Time&);  // flujo de entrada
  friend std::ostream& operator<<(std::ostream&,
                                  const Time&);  // flujo de salida

  // para serializacion y deserializacion JSON
  nlohmann::json toJson() const;
  void fromJson(const nlohmann::json&);
};

#endif  // __TIME_HPP__