#include "recipebook.hpp"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;
using json = nlohmann::json;

// Utileria interna
std::string toLower_book(const std::string& str) {
  std::string lowerStr = str;
  std::transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(),
                 [](unsigned char c) { return std::tolower(c); });
  return lowerStr;
}

// CONSTRUCTOR
RecipeBook::RecipeBook() : quantityRecipes(0) {}

// GETTERS
DoubleLinkedList<Recipe>& RecipeBook::getRecipes() {
  return this->recipes;
}

int RecipeBook::getQuantityRecipes() {
  return this->quantityRecipes;
}

// SETTERS
void RecipeBook::setRecipes(const DoubleLinkedList<Recipe>& r) {
  this->recipes = r;
  this->quantityRecipes = r.getSize();
}

void RecipeBook::setQuantityRecipes(const int& quantity) {
  this->quantityRecipes = quantity;
}

// METODOS
void RecipeBook::insertRecipe(const Recipe& recipe) {
  recipes.insertData(recipes.getLastPos(), recipe);
  quantityRecipes++;
}

bool RecipeBook::deleteRecipe(const std::string& name) {
  Recipe searched;
  searched.setName(name);
  try {
    this->recipes.deleteData(this->recipes.findData(searched));
    this->quantityRecipes--;  // Actualizamos el contador
    return true;
  } catch (const DoubleLinkedList<Recipe>::Exception& ex) {
    return false;
  }
}

void RecipeBook::deleteAllRecipes() {
  this->recipes.deleteAll();
  this->quantityRecipes = 0;
}

Recipe* RecipeBook::searchRecipeByName(const std::string& name) {
  Recipe searched;
  searched.setName(name);
  try {
    return &this->recipes.retrieve(this->recipes.findData(searched));
  } catch (const DoubleLinkedList<Recipe>::Exception& ex) {
    return nullptr;
  }
}

// CORREGIDO: Ahora devuelve DoubleLinkedList<Recipe>
DoubleLinkedList<Recipe> RecipeBook::searchRecipeByCategory(
    const std::string& category) {
  DoubleLinkedList<Recipe> resultList;

  if (recipes.isEmpty())
    return resultList;

  auto aux = recipes.getFirstPos();
  auto last = recipes.getLastPos();

  do {
    if (toLower_book(aux->getData().getCategory()) == toLower_book(category)) {
      resultList.insertData(nullptr, aux->getData());
    }
    if (aux == last)
      break;
    aux = aux->getNext();
  } while (true);

  return resultList;
}

// NOTA: showAllRecipes y showRecipesByCategory FUERON ELIMINADOS
// La clase Menu se encarga de mostrar los datos ahora.

void RecipeBook::sortByName() {
  recipes.quickSort();
}

void RecipeBook::sortByTime() {
  recipes.quickSort(Recipe::compareByPreparationTime);
}

// Serializacion
bool RecipeBook::serialize(const std::string& fileNameS) {
  ofstream file(fileNameS);
  if (!file.is_open())
    return false;

  json js(this->recipes.toJson());
  file << js.dump(4);
  file.close();
  return true;
}

bool RecipeBook::deserialize(const std::string& fileNameD) {
  ifstream file(fileNameD);
  if (!file.is_open())
    return false;

  nlohmann::json js;
  file >> js;
  this->recipes.fromJson(js.at("data"));
  this->quantityRecipes = this->recipes.getSize();  // Actualizar contador
  file.close();
  return true;
}
