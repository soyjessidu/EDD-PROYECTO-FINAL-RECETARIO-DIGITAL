#ifndef __MENU_HPP__
#define __MENU_HPP__

#include <sstream>
#include <string>
#include "../lib/json.hpp"
#include "recipebook.hpp"

// DEFINICION DE COLORES
#define COLOR_RESET "\033[0m"
#define COLOR_RED "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BLUE "\033[34m"
#define COLOR_PURPLE "\033[35m"
#define COLOR_CYAN "\033[36m"
#define COLOR_WHITE "\033[37m"

class Menu {
 private:
  RecipeBook* recipeBook;

  // borderColor permite cambiar el color del marco
  void printHeader(const std::string& title,
                   const std::string& borderColor = COLOR_WHITE);

  std::string readString(const std::string&, const bool& = false);

  int readInt(const std::string& mensaje, int min = -1, int max = -1);

  // insensible a mayusculas/minusculas
  std::string toLower(const std::string&) const;

  // Validacion de Si/No
  bool readYesNo(const std::string& mensaje);

  // Imprime la tabla detallada
  void printRecipeTable(DoubleLinkedList<Recipe>& recipeList);

 public:
  Menu();
  Menu(const RecipeBook& RecipeBook);
  ~Menu();

  // Menus Principales
  void showMainMenu();
  void addRecipeMenu();
  void showRecipesMenu();
  void searchRecipeMenu();
  void deleteRecipeMenu();
  void sortRecipesMenu();

  // Sub-menus
  void modifyIngredientMenu(Recipe& recipe);
  void modifyRecipeMenu();
  void modifyProcedureMenu(Recipe*);

  // para interfaz grafica
  void showLoadingScreen(const std::string& title, int durationMs);
  void sereliazeAndDeserialize();
  void clearScreen();
  void pause();
};

#endif  // __MENU_HPP__