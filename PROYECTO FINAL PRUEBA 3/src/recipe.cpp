#include "recipe.hpp"
#include <algorithm>  // std::transform (usado en toLower)
#include <cctype>     // Para ::tolower
#include <string>

using namespace std;

// CONSTRUCTORES
Recipe::Recipe() {}  // Constructor base

// constructor parametrizado
Recipe::Recipe(const string& n,
               const string& c,
               const Name& a,
               const Time& pT,
               const string& p)
    : name(n), category(c), author(a), preparationTime(pT), procedure(p) {}

// constructor copia
Recipe::Recipe(const Recipe& r) {
  this->name = r.name;
  this->category = r.category;
  this->author = r.author;
  this->preparationTime = r.preparationTime;
  this->procedure = r.procedure;
  this->ingredients = r.ingredients;
}

// Getters (metodos que son para obtener valores)
string Recipe::getName() const {
  return this->name;
}

string Recipe::getCategory() const {
  return this->category;
}

Name Recipe::getAuthor() const {
  return this->author;
}

Time Recipe::getPreparationTime() const {
  return this->preparationTime;
}

string Recipe::getProcedure() const {
  return this->procedure;
}
SimpleLinkedList<Ingredient> Recipe::getIngredients() const {
  return this->ingredients;
}

// Setters (metodos que son  para asignar valores)
void Recipe::setName(const std::string& name) {
  this->name = name;
}
void Recipe::setCategory(const std::string& category) {
  this->category = category;
}
void Recipe::setAuthor(const Name& author) {
  this->author = author;
}
void Recipe::setPreparationTime(const Time& preparationTime) {
  this->preparationTime = preparationTime;
}
void Recipe::setProcedure(const std::string& procedure) {
  this->procedure = procedure;
}
void Recipe::setIngredients(const SimpleLinkedList<Ingredient>& ingredients) {
  this->ingredients = ingredients;
}

// Metodos (Funciones propias de la clase)

// Esta funcion ahora me inserrtara el ingrediente en orden alfabetico.
void Recipe::addIngredient(const Ingredient& newIngredient) {
  this->ingredients.insertSortedData(newIngredient);
}

// Ahora aqui uso mi funcion toLower_recipe para que no importe si lo pone
// a mayusculas/minusculas
bool Recipe::deleteIngredient(const std::string& ingredientName) {
  Ingredient searched;  // Ingrediente a buscar
  searched.setName(ingredientName);

  try {
    this->ingredients.deleteData(this->ingredients.findData(searched));
    return true;
  } catch (const SimpleLinkedList<Ingredient>::Exception& ex) {
    return false;
  }
}

void Recipe::deleteAllIngredients() {
  this->ingredients.deleteAll();
}

Ingredient* Recipe::searchIngredient(const std::string& name) {
  Ingredient searched;  // Ingrediente a buscar
  searched.setName(name);

  try {
    return &this->ingredients.retrieve(this->ingredients.findData(searched));
  } catch (const SimpleLinkedList<Ingredient>& ex) {
    return nullptr;
  }
}

// aqui mi toString convertira el objeto a una cadena de texto
string Recipe::toString() const {
  string recipeStr;
  recipeStr += "Nombre: " + this->name + "\n";
  recipeStr += "Categoria: " + this->category + "\n";
  recipeStr += "Autor: " + this->author.toString() + "\n";
  recipeStr += "Tiempo: " + this->preparationTime.toString() + "\n";
  recipeStr += "Procedimiento: \n" + this->procedure + "\n";
  recipeStr += "Ingredientes: \n" + this->ingredients.toString() + "\n";
  return recipeStr;
}

// comparadores implicitos
bool Recipe::operator==(const Recipe& r) const {
  return DataInput::toLower(this->name) == DataInput::toLower(r.name);
}
bool Recipe::operator<(const Recipe& r) const {
  return this->name < r.name;
}
bool Recipe::operator>(const Recipe& r) const {
  return this->name > r.name;
}
bool Recipe::operator<=(const Recipe& r) const {
  return this->name <= r.name;
}
bool Recipe::operator>=(const Recipe& r) const {
  return this->name >= r.name;
}
bool Recipe::operator!=(const Recipe& r) const {
  return this->name != r.name;
}

int Recipe::compare(const Recipe& other) const {
  return DataInput::toLower(this->name).compare(DataInput::toLower(other.name));
}

int Recipe::compareTo(const Recipe& recipeA, const Recipe& recipeB) {
  return DataInput::toLower(recipeA.name)
      .compare(DataInput::toLower(recipeB.name));
}

int Recipe::compareByName(const Recipe& recipeA, const Recipe& recipeB) {
  return DataInput::toLower(recipeA.name)
      .compare(DataInput::toLower(recipeB.name));
}

int Recipe::compareByAuthor(const Recipe& recipeA, const Recipe& recipeB) {
  return recipeA.author.compareTo(recipeB.author);
}

int Recipe::compareByProcedure(const Recipe& recipeA, const Recipe& recipeB) {
  return recipeA.procedure.compare(recipeB.procedure);
}

int Recipe::compareByCategory(const Recipe& recipeA, const Recipe& recipeB) {
  return DataInput::toLower(recipeA.category)
      .compare(DataInput::toLower(recipeB.category));
}

int Recipe::compareByPreparationTime(const Recipe& recipeA,
                                     const Recipe& recipeB) {
  return recipeA.preparationTime.compareTo(recipeB.preparationTime);
}

nlohmann::json Recipe::toJson() const {
  nlohmann::json js{
      {"name", this->name},
      {"category", this->category},
      {"ingredients", this->ingredients.toJson()},
      {"procedure", this->procedure},
      {"author", this->author.toJson()},
      {"preparationTime", this->preparationTime.toJson()},
  };

  return js;
}

void Recipe::fromJson(const nlohmann::json& js) {
  this->name = js.at("name").get<string>();
  this->category = js.at("category").get<string>();
  this->ingredients.fromJson(js.at("ingredients"));
  this->procedure = js.at("procedure").get<string>();
  this->author.fromJson(js.at("author"));
  this->preparationTime.fromJson(js.at("preparationTime"));
}
