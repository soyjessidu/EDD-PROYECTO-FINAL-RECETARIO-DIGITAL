#ifndef __RECIPEBOOK_HPP__
#define __RECIPEBOOK_HPP__

#include "../lib/json.hpp"
#include "doublelinkedlist.hpp"
#include "recipe.hpp"

class RecipeBook {
 private:
  DoubleLinkedList<Recipe> recipes;
  int quantityRecipes;

 public:
  RecipeBook();

  // Getters
  DoubleLinkedList<Recipe>&
  getRecipes();  // Agregue & para retornar referencia (y sea mas eficiente)
  int getQuantityRecipes();

  // Setters
  void setRecipes(const DoubleLinkedList<Recipe>&);
  void setQuantityRecipes(const int& quantity);

  // (YA NO IMPRIMEN NADA)
  void insertRecipe(const Recipe& recipe);
  bool deleteRecipe(const std::string& name);
  void deleteAllRecipes();

  Recipe* searchRecipeByName(const std::string& name);

  //Devuelve una lista, no un puntero
  DoubleLinkedList<Recipe> searchRecipeByCategory(const std::string& category);

  void sortByName();
  void sortByTime();

  bool serialize(const std::string& fileNameS);
  bool deserialize(const std::string& fileNameD);
};

#endif  // __RECIPEBOOK_HPP__