#include "datainput.hpp"
//para mi insensibilidad de mayusculas y minusculas
std::string DataInput::toLower(std::string miCadena) {
  std::transform(miCadena.begin(), miCadena.end(), miCadena.begin(),
                 [](unsigned char c) { return std::tolower(c); });
  return miCadena;
}
