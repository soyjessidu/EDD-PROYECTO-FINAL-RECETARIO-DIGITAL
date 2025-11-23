#include "menu.hpp"
#include <algorithm>  // Para std::transform (usado en toLower)
#include <cctype>     // Para ::tolower
#include <chrono>  // Para std::chrono::milliseconds, para el tiempo de las animaciones
#include <iomanip>  // Para el diseño de las tablas (setw, left)
#include <iostream>
#include <limits>
#include <sstream>  // Para alinear el procedimiento linea por linea
#include <stdexcept>
#include <string>
#include <thread>  // Para std::this_thread::sleep_for lo que me ayuda para poder hacer las animaciones

using namespace std;

// INTERFAZ

void Menu::printHeader(const string& title, const string& borderColor) {
  cout << borderColor
       << "===================================================" << endl;

  int spaceCount = (51 - title.length()) / 2;
  size_t finalSpaceCount = static_cast<size_t>(std::max(0, spaceCount));
  string spaces = string(finalSpaceCount, ' ');

  // Texto siempre BLANCO con iconos decorativos
  cout << COLOR_WHITE << spaces << "📖 " << title << " 📃" << endl;

  cout << borderColor
       << "===================================================" << COLOR_RESET
       << endl
       << endl;
}

/**
 * @brief Imprime la lista de recetas en formato TABLA DETALLADA.
 * esto meoluciona el problema de texto pegado usando separadores y margenes
 * aqui muestra Ingredientes y Procedimiento debajo de cada receta alineados
 * uso colores AZULES (Cyan) para bordes y BLANCO para texto.
 */
void Menu::printRecipeTable(DoubleLinkedList<Recipe>& recipeList) {
  if (recipeList.isEmpty()) {
    cout << COLOR_YELLOW << "  No hay recetas para mostrar" << COLOR_RESET
         << endl;
    return;
  }

  // --- ENCABEZADO DE LA TABLA ---
  cout << COLOR_CYAN << string(110, '=') << endl;
  cout << COLOR_WHITE;  // Texto de encabezado blanco
  cout << left << setw(4) << "No." << " | " << setw(30) << "NOMBRE" << " | "
       << setw(12) << "CATEGORIA" << " | " << setw(35) << "AUTOR" << " | "
       << setw(8) << "TIEMPO" << endl;
  cout << COLOR_CYAN << string(110, '=') << endl;

  // Datos en BLANCO
  cout << COLOR_WHITE;

  auto aux = recipeList.getFirstPos();
  auto last = recipeList.getLastPos();
  int id = 1;

  if (aux != nullptr) {
    do {
      Recipe& r = aux->getData();
      string autor = r.getAuthor().getFirst() + " " + r.getAuthor().getLast();

      // en mi fila principal
      // agregue espacios extra y separadores o delimitadores "|" para evitar
      // que el texto se pegue
      cout << left << setw(4) << id++ << " | " << setw(30) << r.getName()
           << " | " << setw(12) << r.getCategory() << " | " << setw(35) << autor
           << " | " << setw(8) << r.getPreparationTime().toString() << endl;

      // segunda parte del separador de la tabla
      cout << COLOR_PURPLE << string(110, '-') << COLOR_WHITE
           << endl;  // Separador delgado

      // --- INGREDIENTES ---
      cout << "   " << COLOR_CYAN << "[Ingredientes]: " << COLOR_WHITE << endl;

      // stringstream para leer ingrediente por ingrediente y darle margen
      stringstream ssIng(r.getIngredients().toString());
      string lineIng;
      while (getline(ssIng, lineIng)) {
        if (!lineIng.empty()) {
          cout << "      " << lineIng << endl;  // Margen de 6 espacios
        }
      }

      // --- PROCEDIMIENTO ---
      cout << endl
           << "   " << COLOR_CYAN << "[Procedimiento]: " << COLOR_WHITE << endl;

      // stringstream para que los pasos 1, 2, 3 se vean alineados y no chuecos
      stringstream ssProc(r.getProcedure());
      string lineProc;
      while (getline(ssProc, lineProc)) {
        if (!lineProc.empty()) {
          cout << "      " << lineProc << endl;  // Margen de 6 espacios
        }
      }

      // Separador grueso entre recetas
      cout << COLOR_PURPLE << string(110, '=') << COLOR_WHITE << endl;

      if (aux == last)
        break;
      aux = aux->getNext();

    } while (true);
  }

  cout << COLOR_RESET << endl;
  cout << "Total encontradas: " << recipeList.getSize() << endl << endl;
}

// lectura segura de enteros
// Evita que el programa se trabe si el chef solo da enter o escribe letras
int Menu::readInt(const std::string& mensaje, int min, int max) {
  std::string input;
  int number;
  while (true) {
    std::cout << mensaje;
    getline(std::cin, input);

    // Si esta vacio (solo dio Enter), mostramos error y pedimos de nuevo
    if (input.empty()) {
      cout << COLOR_RED << " [!] Debe ingresar una opcion. Intente de nuevo."
           << COLOR_RESET << endl;
      continue;
    }

    try {
      size_t pos;
      number = std::stoi(input, &pos);

      // Validar si escribieron letras despues del numero (ejem: "10abc")
      if (pos < input.length()) {
        throw invalid_argument("Caracteres extra detectados");
      }

      if (min != -1 && number < min) {
        cout << COLOR_RED << " [!] El numero debe ser mayor o igual a " << min
             << COLOR_RESET << endl;
        continue;
      }
      if (max != -1 && number > max) {
        cout << COLOR_RED << " [!] El numero debe ser menor o igual a " << max
             << COLOR_RESET << endl;
        continue;
      }
      return number;

    } catch (const std::invalid_argument& e) {
      // EXCEPCION, capturamos si escriben letras puras
      cout << COLOR_RED
           << " [!] Entrada invalida. Ingrese solo numeros enteros."
           << COLOR_RESET << endl;
    } catch (const std::out_of_range& e) {
      // EXCEPCION, capturamos si el numero es demasiado gigante
      cout << COLOR_RED << " [!] Numero demasiado grande." << COLOR_RESET
           << endl;
    }
  }
}

std::string Menu::readString(const std::string& mensaje,
                             const bool& emptyAllowed) {
  string result;
  while (true) {
    cout << mensaje;
    getline(cin, result);

    if (result.empty() && !emptyAllowed) {
      cout << COLOR_RED << " [!] No se puede dejar vacio. Intente de nuevo."
           << COLOR_RESET << endl;
    } else
      break;
  }
  return result;
}

// validacion estricta para preguntas de Si/No (s/n)
// evitamos que el programa continue si el usuario escribe cualquier otra letra
bool Menu::readYesNo(const std::string& mensaje) {
  while (true) {
    std::string input = readString(mensaje);
    char c = tolower(input[0]);

    // Solo aceptamos s o n. Si ponen otra cosa, repetimos.
    if (input.length() == 1 && (c == 's' || c == 'n')) {
      return (c == 's');
    }
    cout << COLOR_RED
         << " [!] Opcion invalida. Por favor ingrese 's' (Si) o 'n' (No)."
         << COLOR_RESET << endl;
  }
}

// esta funcion es la que me va a permitir que si el usuario escribe ya sea en
// minusculas o mayusculas, eso que escriba se transforme automaticamente a
// minusculas y asi no haya falla en colocar el de como se registro la receta o
// el ingrediente en mi recetario y sus funciones
std::string Menu::toLower(const std::string& str) const {
  std::string lowerStr = str;
  std::transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(),
                 [](unsigned char c) { return std::tolower(c); });
  return lowerStr;
}

// metodo o funcion que limpiara la pantalla de la consola
// agregue que tambien se pudiera limpiar la pantalla para linux/mac
// para que sea funcional en donde quiera que lo ejecute el usuario de donde sea
// cliente ya sea windows, linux, mac.
void Menu::clearScreen() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

// mi metodo de pause
void Menu::pause() {
  cout << "\n\nPresione Enter para continuar...";
  if (cin.rdbuf()->in_avail() > 0) {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
  } else {
    cin.get();
  }
}

// CONSTRUCTORES
Menu::Menu() {
  // utilizamos try catch para proteccion de memoria
  try {
    recipeBook = new RecipeBook();
  } catch (const std::bad_alloc& e) {
    cerr << COLOR_RED << "Error fatal: No hay memoria suficiente."
         << COLOR_RESET << endl;
    exit(1);
  }
}

Menu::Menu(const RecipeBook& rb) {
  try {
    recipeBook = new RecipeBook(rb);
  } catch (const std::bad_alloc& e) {
    cerr << COLOR_RED << "Error fatal: No hay memoria suficiente."
         << COLOR_RESET << endl;
    exit(1);
  }
}

Menu::~Menu() {
  cout << "\nLiberando memoria..." << endl;
  if (recipeBook != nullptr) {
    delete recipeBook;
    recipeBook = nullptr;
  }
}

//  MENU PRINCIPAL
void Menu::showMainMenu() {
  int option;
  do {
    clearScreen();
    // BORDE BLANCO
    cout << COLOR_WHITE
         << "===================================================" << endl;
    cout << "***************************************************" << endl;
    cout << "| *                                              *|" << endl;
    cout << "| *          📖    [ RECETARIO ]    📖           *|" << endl;
    cout << "| *                                              *|" << endl;
    cout << "===================================================" << endl;
    cout << "***************************************************" << endl;
    cout << "-------------------------------------------------*|" << endl;
    cout << "| 1. ✏  Agregar nueva receta                     *|" << endl;
    cout << "| 2. 📝 Mostrar recetas                          *|" << endl;
    cout << "| 3. 🔍 Buscar una receta                        *|" << endl;
    cout << "| 4. ✒  Modificar una receta                     *|" << endl;
    cout << "| 5. 🗑  Eliminar una receta                      *|" << endl;
    cout << "| 6. 📊 Ordenar recetas                          *|" << endl;
    cout << "| 7. 💾 Guardar / 📤 Cargar recetario            *|" << endl;
    cout << "--------------------------------------------------|" << endl;
    cout << "| 8. Salir                                        |" << endl;
    cout << "--------------------------------------------------|" << endl;
    cout << "***************************************************" << COLOR_RESET
         << endl;

    // Utilice readInt en lugar de cin >>
    // ya que me evita que el programa se trabe si el chef solo da enter
    // evita bucles infinitos si escribe letras
    // y valida automaticamente que sea del 1 al 8.
    option = readInt("\nSeleccione una opcion: ", 1, 8);
    try {
      switch (option) {
        case 1:
          addRecipeMenu();
          break;
        case 2:
          showRecipesMenu();
          break;
        case 3:
          searchRecipeMenu();
          break;
        case 4:
          modifyRecipeMenu();
          break;
        case 5:
          deleteRecipeMenu();
          break;
        case 6:
          sortRecipesMenu();
          break;
        case 7:
          sereliazeAndDeserialize();
          break;
        case 8:
          cout << "\n¡Hasta pronto!" << endl;
          break;
        default:
          // readInt ya valida el rango 1-8, asi que esto rara vez se ejecutara,
          // pero es buena practica dejarlo.
          break;
      }
    } catch (const exception& e) {
      cout << COLOR_RED << "\n[ERROR INESPERADO]: " << e.what() << COLOR_RESET
           << endl;
      pause();
    }

  } while (option != 8);
}

// SUB MENU AGREGAR RECETA
void Menu::addRecipeMenu() {
  clearScreen();
  string name, category, procedure, authorFirst, authorLast;
  int prepHour, prepMinute;

  // Borde MORADO para Submenus
  printHeader("AGREGAR NUEVA RECETA", COLOR_PURPLE);

  name = this->readString("Nombre de la receta: ");

  // Menu de seleccion de categoria
  int catOption;
  do {
    cout << "\nSeleccione una Categoria:" << endl;
    cout << "  1. Desayuno" << endl;
    cout << "  2. Comida" << endl;
    cout << "  3. Cena" << endl;
    cout << "  4. Navideño" << endl;
    cout << "Opcion: ";

    // Validacion
    string input;
    getline(cin, input);
    if (input.empty()) {
      cout << COLOR_RED << "Debe ingresar una opcion." << COLOR_RESET << endl;
      catOption = 0;  // Forzar repeticion
      continue;
    }
    try {
      catOption = stoi(input);
    } catch (...) {
      catOption = 0;  // Entrada no numerica
    }

    if (catOption < 1 || catOption > 4) {
      cout << COLOR_RED << "Opcion invalida. Ingrese un numero (1-4)."
           << COLOR_RESET << endl;
    }
  } while (catOption < 1 || catOption > 4);

  switch (catOption) {
    case 1:
      category = "Desayuno";
      break;
    case 2:
      category = "Comida";
      break;
    case 3:
      category = "Cena";
      break;
    case 4:
      category = "Navideño";
      break;
  }

  authorFirst = this->readString("Nombre(s) del Autor: ");
  authorLast = this->readString("Apellido(s) del Autor: ");
  Name author(authorLast, authorFirst);

  // Validacion de Tiempos con readInt (es mas seguro)
  cout << "\nTiempo de preparacion:" << endl;
  prepHour = readInt("  Horas (0 o mas): ", 0);
  prepMinute = readInt("  Minutos (0-59): ", 0, 59);
  Time prepTime(prepHour, prepMinute);

  // Bucle para agregar procedimiento paso a paso
  cout << "\nProcedimiento (pasos a seguir):" << endl;
  string step;
  int stepCount = 1;
  bool addMoreSteps;
  procedure = "";  // Limpiamos

  do {
    step = this->readString("Paso " + to_string(stepCount) + ": ");
    procedure +=
        to_string(stepCount) + ". " + step + "\n";  // Agregamos al string
    stepCount++;

    // validacion estricta s/n
    addMoreSteps = readYesNo("¿Deseas agregar otro paso? (s/n): ");

  } while (addMoreSteps);

  Recipe newRecipe(name, category, author, prepTime, procedure);

  // Bucle para agregar ingredientes
  bool addMoreIng;
  do {
    clearScreen();
    printHeader("Agregando Ingredientes a '" + newRecipe.getName() + "'",
                COLOR_PURPLE);
    cout << "(Recuerda que se ordenaran alfabeticamente)" << endl;

    string iName = this->readString("Nombre del Ingrediente: ");
    string iQty = this->readString("Cantidad (Ej: 200, 2, 1/2): ");
    string iUnit = this->readString("Unidad Ej: gr, ml, tazas, pzas: ");

    Ingredient newIngredient(iName, iQty, iUnit);
    newRecipe.addIngredient(newIngredient);  // Esta funcion ya inserta ordenado

    cout << COLOR_GREEN << "\nIngrediente agregado." << COLOR_RESET << endl;

    // validacion estricta s/n
    addMoreIng = readYesNo("¿Desea agregar otro ingrediente? (s/n): ");

  } while (addMoreIng);

  // aqui se ve la animacion de guardado
  showLoadingScreen("Guardando receta en el libro...", 1500);

  recipeBook->insertRecipe(newRecipe);
  cout << COLOR_GREEN << "\n¡Receta '" << newRecipe.getName()
       << "' guardada con exito!" << COLOR_RESET << endl;
  pause();
}

// SUB MENU MOSTRAR RECETAS
void Menu::showRecipesMenu() {
  clearScreen();
  printHeader("MOSTRAR RECETAS", COLOR_PURPLE);
  cout << "1. Mostrar todas las recetas" << endl;
  cout << "2. Filtrar por categoria" << endl;
  cout << "3. Regresar" << endl;

  int option = readInt("\nSeleccione una opcion: ", 1, 3);

  if (option == 1) {
    clearScreen();
    printHeader("TODAS LAS RECETAS", COLOR_CYAN);
    // Se muestra la tabla DETALLADA (Azul/Blanco)
    printRecipeTable(recipeBook->getRecipes());
  } else if (option == 2) {
    cout << "\nSeleccione una Categoria:" << endl;
    cout << "  1. Desayuno\n  2. Comida\n  3. Cena\n  4. Navideño" << endl;

    int catOpt = readInt("Opcion: ", 1, 4);
    string cat;
    if (catOpt == 1)
      cat = "Desayuno";
    else if (catOpt == 2)
      cat = "Comida";
    else if (catOpt == 3)
      cat = "Cena";
    else
      cat = "Navideño";

    clearScreen();
    printHeader("CATEGORIA: " + cat, COLOR_CYAN);
    DoubleLinkedList<Recipe> results = recipeBook->searchRecipeByCategory(cat);
    printRecipeTable(results);
  }
  if (option != 3)
    pause();
}

// SUB MENU BUSCAR RECETAS
void Menu::searchRecipeMenu() {
  // Validacion inicial: Si esta vacio, no tiene caso entrar al bucle
  if (recipeBook->getRecipes().isEmpty()) {
    clearScreen();
    printHeader("BUSCAR RECETA", COLOR_PURPLE);
    cout << COLOR_YELLOW << "El recetario esta vacio." << COLOR_RESET << endl;
    pause();
    return;
  }

  int option;
  // mantenemos al usuario aqui hasta que elija salir (3)
  do {
    clearScreen();
    printHeader("BUSCAR RECETA", COLOR_PURPLE);

    cout << "1. Buscar por Nombre" << endl;
    cout << "2. Buscar por Categoria (Primera coincidencia)" << endl;
    cout << "3. Regresar al Menu Principal" << endl;

    option = readInt("\nSeleccione una opcion: ", 1, 3);

    if (option == 3)
      break;  // aqui se rompe el bucle y regresa al menu principal

    Recipe* foundRecipe = nullptr;
    string searchTerm;
    DoubleLinkedList<Recipe> catResults;

    if (option == 1) {
      searchTerm =
          this->readString("Ingrese el nombre de la receta a buscar: ");

      // animacion
      showLoadingScreen("Buscando en el recetario...", 1500);
      foundRecipe = recipeBook->searchRecipeByName(searchTerm);
    } else if (option == 2) {
      int catOption;
      cout << "\nSeleccione una Categoria:" << endl;
      cout << "  1. Desayuno\n  2. Comida\n  3. Cena\n  4. Navideño" << endl;
      catOption = readInt("Opcion: ", 1, 4);

      switch (catOption) {
        case 1:
          searchTerm = "Desayuno";
          break;
        case 2:
          searchTerm = "Comida";
          break;
        case 3:
          searchTerm = "Cena";
          break;
        case 4:
          searchTerm = "Navideño";
          break;
      }

      // animacion
      showLoadingScreen("Filtrando por categoria...", 1500);
      catResults = recipeBook->searchRecipeByCategory(searchTerm);

      if (!catResults.isEmpty()) {
        // Tomamos la primera coincidencia
        foundRecipe = &catResults.getFirstPos()->getData();
      }
    }

    // MOSTRAR RESULTADOS
    clearScreen();
    if (foundRecipe != nullptr) {
      cout << COLOR_GREEN << "\n--- ¡RECETA ENCONTRADA! ---" << COLOR_RESET
           << endl;

      // aqui se muestra la tabla DETALLADA
      DoubleLinkedList<Recipe> temp;
      temp.insertData(nullptr, *foundRecipe);
      printRecipeTable(temp);

    } else {
      cout << COLOR_RED
           << "\n[X] No se encontro ninguna receta con el criterio '"
           << searchTerm << "'." << COLOR_RESET << endl;
    }

    // en esta pausa el usuario ve el resultado
    pause();

  } while (option != 3);
}

// SUB MENU ELIMINAR RECETA

void Menu::deleteRecipeMenu() {
  while (true) {
    clearScreen();
    printHeader("ELIMINAR RECETA", COLOR_PURPLE);

    if (recipeBook->getRecipes().isEmpty()) {
      cout << COLOR_YELLOW << "El recetario esta vacio." << COLOR_RESET << endl;
      pause();
      return;
    }

    // Mostramos las recetas disponibles con detalle
    printRecipeTable(recipeBook->getRecipes());

    cout << "1. Eliminar una receta por nombre" << endl;
    cout << "2. Eliminar TODAS las recetas" << endl;
    cout << "3. Cancelar" << endl;

    int option = readInt("\nSeleccione una opcion: ", 1, 3);

    if (option == 1) {
      string name = readString("Ingrese el nombre exacto de la receta: ");
      if (recipeBook->deleteRecipe(name)) {
        cout << COLOR_GREEN << "\n[OK] Receta eliminada con exito."
             << COLOR_RESET << endl;
      } else {
        cout << COLOR_RED << "\n[X] Error: No se encontro la receta."
             << COLOR_RESET << endl;
      }
    } else if (option == 2) {
      cout << COLOR_RED << "\n¡ADVERTENCIA! Se borraran TODOS los datos."
           << COLOR_RESET << endl;

      // validacion s/n
      if (readYesNo("¿Esta seguro? (s/n): ")) {
        recipeBook->deleteAllRecipes();
        cout << COLOR_GREEN << "\n[OK] Todas las recetas han sido eliminadas."
             << COLOR_RESET << endl;
      } else {
        cout << COLOR_YELLOW << "Operacion cancelada." << COLOR_RESET << endl;
      }
    }
    if (option == 3)
      return;

    pause();
  }
}

// SUB MENU MODIFICAR RECETA

void Menu::modifyRecipeMenu() {
  clearScreen();
  printHeader("MODIFICAR RECETA", COLOR_PURPLE);

  string name =
      this->readString("Ingrese el nombre de la receta a modificar: ");
  Recipe* recipe = recipeBook->searchRecipeByName(name);

  if (recipe == nullptr) {
    cout << COLOR_RED << "\n[X] No se encontro la receta." << COLOR_RESET
         << endl;
    pause();
    return;
  }

  int option;
  do {
    clearScreen();
    printHeader("EDITANDO: " + recipe->getName(), COLOR_PURPLE);

    // Tabla (Azul/Blanco)
    DoubleLinkedList<Recipe> temp;
    temp.insertData(nullptr, *recipe);
    printRecipeTable(temp);

    cout << "1. Cambiar nombre" << endl;
    cout << "2. Cambiar categoria" << endl;
    cout << "3. Cambiar autor (Nombre y Apellido)" << endl;
    cout << "4. Cambiar tiempo de preparacion" << endl;
    cout << "5. Cambiar procedimiento" << endl;
    cout << "6. Administrar ingredientes" << endl;
    cout << "7. Volver al menu principal" << endl;

    option = readInt("\nSeleccione que desea modificar: ", 1, 7);

    string tempStr;
    switch (option) {
      case 1:  // NOMBRE
        tempStr = this->readString("Ingrese el nuevo nombre: ");
        showLoadingScreen("Actualizando nombre...", 1000);
        recipe->setName(tempStr);
        cout << COLOR_GREEN << ">> Nombre actualizado." << COLOR_RESET << endl;
        pause();
        break;

      case 2: {  // CATEGORIA
        cout << "\nSeleccione una Nueva Categoria:\n1. Desayuno\n2. Comida\n3. "
                "Cena\n4. Navideño"
             << endl;
        int catOption = readInt("Opcion: ", 1, 4);

        if (catOption == 1)
          tempStr = "Desayuno";
        else if (catOption == 2)
          tempStr = "Comida";
        else if (catOption == 3)
          tempStr = "Cena";
        else
          tempStr = "Navideño";

        showLoadingScreen("Actualizando categoria...", 1000);
        recipe->setCategory(tempStr);
        cout << COLOR_GREEN << ">> Categoria actualizada." << COLOR_RESET
             << endl;
        pause();
        break;
      }

      case 3: {  // AUTOR
        // Pedimos Nombre y Apellido por separado
        string first = this->readString("Nuevo(s) nombre(s) del autor: ");
        string last = this->readString("Nuevo(s) apellido(s) del autor: ");

        showLoadingScreen("Actualizando autor...", 1000);
        recipe->setAuthor(Name(last, first));

        cout << COLOR_GREEN << ">> Autor actualizado correctamente."
             << COLOR_RESET << endl;
        pause();
      } break;

      case 4: {  // TIEMPO
        int h, m;
        cout << "Nuevo tiempo (horas): ";
        cin >> h;
        cout << "Nuevo tiempo (minutos): ";
        cin >> m;
        cin.get();

        showLoadingScreen("Actualizando tiempo...", 1000);
        recipe->setPreparationTime(Time(h, m));
        cout << COLOR_GREEN << ">> Tiempo actualizado." << COLOR_RESET << endl;
        pause();
      } break;

      case 5:  // PROCEDIMIENTO
        this->modifyProcedureMenu(recipe);
        break;

      case 6:  // INGREDIENTES
        modifyIngredientMenu(*recipe);
        break;
    }
  } while (option != 7);
}

// SUB MENU MODIFICAR PROCEDIMIENTO

void Menu::modifyProcedureMenu(Recipe* modiPro) {
  // Validacion inicial
  if (modiPro->getProcedure().empty()) {
    cout << COLOR_YELLOW
         << "No hay un procedimiento registrado para esta receta."
         << COLOR_RESET << endl;
    cout << "Regresando..." << endl;
    pause();
    return;
  }

  int option;
  // bucle para mostrar cambios en tiempo real
  do {
    clearScreen();
    printHeader("MODIFICAR PROCEDIMIENTO", COLOR_PURPLE);

    // Mostramos procedimiento actual alineado
    cout << COLOR_CYAN << "--- PASOS ACTUALES DE: " << COLOR_WHITE
         << modiPro->getName() << COLOR_CYAN << " ---" << COLOR_RESET << endl;
    stringstream ss(modiPro->getProcedure());
    string line;
    while (getline(ss, line)) {
      if (!line.empty())
        cout << "   " << COLOR_WHITE << line << COLOR_RESET << endl;
    }
    cout << string(50, '-') << endl;

    cout << "1. Cambiar TODO el procedimiento" << endl;
    cout << "2. Editar un SOLO paso" << endl;
    cout << "3. Regresar" << endl;

    option = readInt("\nSeleccione una opcion: ", 1, 3);

    if (option == 3)
      break;

    switch (option) {
      case 1: {  // --- MODIFICAR TODO ---
        cout << COLOR_RED << "\n[!] El procedimiento anterior se borrara."
             << COLOR_RESET << endl;
        cout << "Ingrese el nuevo procedimiento:" << endl;

        string step, newProcedure;
        int stepCount = 1;
        bool addMore;

        do {
          cout << "Paso " << stepCount << ": ";
          getline(cin, step);
          newProcedure += to_string(stepCount) + ". " + step + "\n";

          cout << "¿Agregar otro paso? (s/n): ";
          char c;
          cin >> c;
          cin.get();
          addMore = (c == 's' || c == 'S');
          stepCount++;
        } while (addMore);

        // animacion
        showLoadingScreen("Guardando nuevo procedimiento...", 1500);
        modiPro->setProcedure(newProcedure);
        cout << COLOR_GREEN << "Procedimiento actualizado." << COLOR_RESET
             << endl;
        pause();
      } break;

      case 2: {  // --- EDITAR UN SOLO PASO ---
        string procedure = modiPro->getProcedure();

        int totalSteps = 0;
        stringstream countSS(procedure);
        string tempLine;
        while (getline(countSS, tempLine)) {
          if (!tempLine.empty())
            totalSteps++;
        }

        int stepNumber;
        do {
          stepNumber = readInt("Ingrese el numero del paso a modificar: ", 1,
                               totalSteps);
          if (stepNumber < 1 || stepNumber > totalSteps) {
            cout << COLOR_RED << "[!] Paso inexistente." << COLOR_RESET << endl;
          }
        } while (stepNumber < 1 || stepNumber > totalSteps);

        string modiStep = this->readString("Ingrese la correccion del paso: ");
        modiStep.insert(0, to_string(stepNumber) + ". ");

        // Reconstruir el procedimiento
        stringstream ssRebuild(modiPro->getProcedure());
        string lineRebuild, result;
        int actualLine = 1;

        while (getline(ssRebuild, lineRebuild)) {
          if (!lineRebuild.empty()) {
            if (actualLine == stepNumber)
              result += modiStep + "\n";
            else
              result += lineRebuild + "\n";
            actualLine++;
          }
        }

        // animacion
        showLoadingScreen("Actualizando paso...", 1000);
        modiPro->setProcedure(result);
        cout << COLOR_GREEN << "Paso modificado con exito." << COLOR_RESET
             << endl;
        pause();
      } break;
    }
  } while (option != 3);
}

// SUB MENU MODIFICAR INGREDIENTE

void Menu::modifyIngredientMenu(Recipe& recipe) {
  int option;
  do {
    clearScreen();
    printHeader("INGREDIENTES DE: " + recipe.getName(), COLOR_CYAN);

    // Usamos el toString del ingrediente
    cout << COLOR_WHITE << recipe.getIngredients().toString() << COLOR_RESET
         << endl;
    cout << string(50, '-') << endl;

    cout << "1. Agregar ingrediente" << endl;
    cout << "2. Eliminar ingrediente" << endl;
    cout << "3. Modificar cantidad/unidad" << endl;
    cout << "4. Eliminar TODOS" << endl;
    cout << "5. Volver" << endl;

    option = readInt("\nSeleccione una opcion: ", 1, 5);

    if (option == 1) {
      string iName = readString("Nombre: ");
      string iQty = readString("Cantidad: ");
      string iUnit = readString("Unidad: ");

      showLoadingScreen("Agregando...", 800);
      recipe.addIngredient(Ingredient(iName, iQty, iUnit));
      cout << COLOR_GREEN << "Ingrediente agregado." << COLOR_RESET << endl;
      pause();
    } else if (option == 2) {
      string name = readString("Nombre del ingrediente a eliminar: ");
      showLoadingScreen("Eliminando...", 800);
      if (recipe.deleteIngredient(name)) {
        cout << COLOR_GREEN << "Ingrediente eliminado." << COLOR_RESET << endl;
      } else {
        cout << COLOR_RED << "Ingrediente no encontrado." << COLOR_RESET
             << endl;
      }
      pause();
    } else if (option == 3) {
      string name = readString("Nombre del ingrediente a modificar: ");
      Ingredient* ing = recipe.searchIngredient(name);

      if (ing != nullptr) {
        cout << "Actual: " << ing->toString() << endl;
        string newQty =
            readString("Nueva cantidad (Enter para saltar): ", true);
        string newUnit = readString("Nueva unidad (Enter para saltar): ", true);

        showLoadingScreen("Actualizando...", 800);
        if (!newQty.empty())
          ing->setQuantity(newQty);
        if (!newUnit.empty())
          ing->setUnit(newUnit);
        cout << COLOR_GREEN << "Ingrediente actualizado." << COLOR_RESET
             << endl;
      } else {
        cout << COLOR_RED << "Ingrediente no encontrado." << COLOR_RESET
             << endl;
      }
      pause();
    } else if (option == 4) {
      // validacio s/n
      if (readYesNo("¿Borrar todo? (s/n): ")) {
        showLoadingScreen("Vaciando lista de ingredientes...", 1000);
        recipe.deleteAllIngredients();
        cout << COLOR_GREEN << "Lista de ingredientes vaciada." << COLOR_RESET
             << endl;
      }
      pause();
    }
  } while (option != 5);
}

// SUB MENU ORDENAR RECETAS

void Menu::sortRecipesMenu() {
  clearScreen();
  printHeader("ORDENAR RECETAS", COLOR_PURPLE);

  if (recipeBook->getRecipes().isEmpty()) {
    cout << COLOR_YELLOW << "El recetario esta vacio." << COLOR_RESET << endl;
    pause();
    return;
  }

  cout << "1. Ordenar por Nombre (A-Z)" << endl;
  cout << "2. Ordenar por Tiempo de Preparacion" << endl;
  cout << "3. Regresar" << endl;

  int option = readInt("\nSeleccione una opcion: ", 1, 3);

  if (option == 1) {
    showLoadingScreen("Ordenando alfabeticamente (A-Z)...", 1500);
    recipeBook->sortByName();
    cout << COLOR_GREEN << "\n[OK] Recetario ordenado por nombre."
         << COLOR_RESET << endl;
    printRecipeTable(recipeBook->getRecipes());
  } else if (option == 2) {
    showLoadingScreen("Ordenando por tiempo de preparacion...", 1500);
    recipeBook->sortByTime();
    cout << COLOR_GREEN << "\n[OK] Recetario ordenado por tiempo."
         << COLOR_RESET << endl;
    printRecipeTable(recipeBook->getRecipes());
  }
  if (option != 3)
    pause();
}

// SUB MENU PARA GUARDAR Y LEER AL DISCO, SERIALIZAR/DESERIALIZAR

void Menu::sereliazeAndDeserialize() {
  clearScreen();
  printHeader("GUARDAR / CARGAR RECETARIO", COLOR_PURPLE);
  cout << "1. Guardar a archivo (JSON)" << endl;
  cout << "2. Cargar desde archivo (JSON)" << endl;
  cout << "3. Regresar" << endl;

  int option = readInt("Opcion: ", 1, 3);

  if (option == 1 || option == 2) {
    string filename = readString("Nombre del archivo (ej: datos.json): ");

    if (option == 1) {
      showLoadingScreen("Guardando recetario en disco...", 2000);
      if (recipeBook->serialize(filename)) {
        cout << COLOR_GREEN << "\n[OK] Recetario guardado exitosamente en '"
             << filename << "'." << COLOR_RESET << endl;
      } else {
        cout << COLOR_RED << "\n[X] Error al guardar el archivo." << COLOR_RESET
             << endl;
      }
    } else {
      showLoadingScreen("Leyendo datos del archivo...", 2000);
      // excepcion json
      try {
        if (recipeBook->deserialize(filename)) {
          cout << COLOR_GREEN << "\n[OK] Datos cargados exitosamente."
               << COLOR_RESET << endl;
          printRecipeTable(recipeBook->getRecipes());
        } else {
          cout << COLOR_RED
               << "\n[X] Error: No se pudo leer el archivo (verifica que "
                  "exista)."
               << COLOR_RESET << endl;
        }
      } catch (const std::exception& e) {
        cout << COLOR_RED
             << "\n[X] El archivo JSON esta corrupto o tiene formato invalido."
             << COLOR_RESET << endl;
      }
    }
    pause();
  }
}

// Muestra una barra de carga animada
void Menu::showLoadingScreen(const std::string& title, int durationMs) {
  clearScreen();
  int steps = 20;  // Cantidad de bloques
  int stepTime = durationMs / steps;

  cout << "\n\n\n";
  cout << "\t" << COLOR_CYAN << title << COLOR_RESET << "\n\n";

  for (int i = 0; i <= steps; ++i) {
    cout << "\r\t" << COLOR_PURPLE << "[";
    for (int j = 0; j < i; ++j)
      cout << "█";
    for (int j = i; j < steps; ++j)
      cout << "░";
    cout << "] " << (i * 100 / steps) << "%" << COLOR_RESET << flush;
    std::this_thread::sleep_for(std::chrono::milliseconds(stepTime));
  }

  cout << "\n\n\t" << COLOR_GREEN << "¡Completado!" << COLOR_RESET << endl;
  std::this_thread::sleep_for(std::chrono::milliseconds(500));
  clearScreen();
}