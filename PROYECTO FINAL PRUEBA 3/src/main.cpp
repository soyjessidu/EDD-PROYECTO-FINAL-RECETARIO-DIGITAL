#ifdef _WIN32
    #include <windows.h> // Solo se incluye si es Windows
//biblioteca que me permite añadir caracteres como acentos,
// y la visualizacion de los emojis en el programa
#else
    #include <clocale>   // Librería estándar para Linux/Mac
#endif

#include "menu.hpp"

int main() {
    #ifdef _WIN32
    // metodos que son parte del windows.h
        SetConsoleOutputCP(65001);
        SetConsoleCP(65001);
    #else
        std::setlocale(LC_ALL, ""); 
    #endif


  // de mi clase menu, a quien llamare aplicacion de receta, este mostrara mi
  // menu donde se se portan mis demas menus y submenus
  Menu myRecipeApp;

  myRecipeApp.showMainMenu();

  return 0;
}
