#ifndef __RECIPE_HPP__
#define __RECIPE_HPP__

#include <string>
#include "../lib/json.hpp"

// incluimos las clases para su respectiva composicion entre ellas
#include "datainput.hpp"
#include "ingredient.hpp"
#include "name.hpp"
#include "simplelinkedlist.hpp"
#include "time.hpp"

class Recipe {
 private:
  std::string name;
  std::string category;
  std::string procedure;  // procedure: procedimiento

  // aqui aplicamos composicion, ya que tengo las clases Name y Time como
  // atributos
  Name author;
  Time preparationTime;

  // almacenara datos de tipo ingrediente, el cual podra
  // guardar hasta 1024 elementos (ingredientes) aqui aplica la COMPOSICION
  SimpleLinkedList<Ingredient> ingredients;

 public:
  Recipe();  // constructor base
  Recipe(const std::string& name,
         const std::string& category,
         const Name& author,
         const Time& preparationTime,
         const std::string& procedure);  // constructor parametrizado
  Recipe(const Recipe&);                 // Constructor copia

  // getters (metodos que son para obtener valores)
  std::string getName() const;
  std::string getCategory() const;
  Name getAuthor() const;
  Time getPreparationTime() const;
  std::string getProcedure() const;
  SimpleLinkedList<Ingredient> getIngredients() const;

  // setters (metodos que son para asignar valores)
  void setName(const std::string& name);
  void setCategory(const std::string& category);
  void setAuthor(const Name& author);
  void setPreparationTime(const Time& preparationTime);
  void setProcedure(const std::string& procedure);
  void setIngredients(const SimpleLinkedList<Ingredient>& ingredients);

  // metodos (Funciones propias de la clase)
  void addIngredient(const Ingredient& newIngredient);
  bool deleteIngredient(const std::string& ingredientName);
  void deleteAllIngredients();  // deleteAll: eliminar TODOS los ingredientes

  /* Quite el const al final ya que de mi funcion original era const, lo que me
  obligaba a crear una copia temporal de la lista de ingredientes Al quitarlo,
  asi pude operar en la lista this->ingredients real, osea en la original y asi
  devolver un puntero real*/
  Ingredient* searchIngredient(
      const std::string& name);  // searchIngredient : buscar Ingrediente

  std::string toString() const;

  // comparadores implicitos (estos son los comparadores que se usan con <, >,
  // ==, etc.)
  bool operator==(const Recipe& r) const;
  bool operator<(const Recipe& r) const;
  bool operator>(const Recipe& r) const;
  bool operator<=(const Recipe& r) const;
  bool operator>=(const Recipe& r) const;
  bool operator!=(const Recipe& r) const;

  // Comparadores Explícitos
  int compare(const Recipe&) const;
  static int compareTo(const Recipe&, const Recipe&);

  static int compareByName(const Recipe&, const Recipe&);
  static int compareByAuthor(const Recipe&, const Recipe&);
  static int compareByProcedure(const Recipe&, const Recipe&);
  static int compareByCategory(const Recipe&, const Recipe&);
  static int compareByPreparationTime(const Recipe&, const Recipe&);

  // serializacion y deserealizacion con json
  nlohmann::json toJson() const;
  void fromJson(const nlohmann::json&);
};

#endif  // __RECIPE_HPP__