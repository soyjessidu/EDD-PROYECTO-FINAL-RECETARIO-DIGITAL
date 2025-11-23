#ifndef __SIMPLELINKEDLIST_HPP__
#define __SIMPLELINKEDLIST_HPP__

#include <exception>
#include <sstream>
#include <string>

// LISTA SIMPLEMENTE LIGADA LINEAL SIN ENCABEZADO (LSLLSE)

// DEFINICION
template <class T>
class SimpleLinkedList {
  class Node;

 public:
  typedef Node* Position;

  class Exception : public std::exception {  // CLASE EXCEPCION
   private:
    std::string msg;

   public:
    // CONSTRUCTORES
    Exception() noexcept : msg("Error indefinido") {}
    Exception(const Exception& ex) noexcept : msg(ex.msg) {}
    Exception(const std::string& m) : msg(m) {}

    // OPERADOR ASIGNACION
    Exception& operator=(const Exception& ex) noexcept {
      msg = ex.msg;
      return *this;
    }

    // DESTRUCTOR
    virtual ~Exception() {}

    // METODO "WHAT"
    virtual const char* what() const noexcept { return msg.c_str(); }
  };

 private:
  class Node {  // CLASE NODO
   private:
    T data;
    Position next = nullptr;

   public:
    // CONSTRUCTORES
    Node();
    Node(const T&);

    // GETTERS
    T& getData();
    Position getNext() const;

    // SETTERS
    void setData(const T&);
    void setNext(const Position&);
  };

  Position anchor = nullptr;  // ANCLA

  bool isValidPos(const Position&) const;
  void add(const SimpleLinkedList<T>&);

  void simpleInsert(const Position&, const T&);

 public:
  // CONSTRUCTORES
  SimpleLinkedList();
  SimpleLinkedList(const SimpleLinkedList<T>&);

  // DESTRUCTOR
  ~SimpleLinkedList();

  // FUNCIONES
  bool isEmpty() const;

  void insertData(const Position&, const T&);

  void insertSortedData(const T&);
  void insertSortedData(const T&, int(const T&, const T&));

  void deleteData(const Position&);

  Position getFirstPos() const;
  Position getLastPos() const;
  Position getPrevPos(const Position&) const;
  Position getNextPos(const Position&) const;

  Position findData(const T&) const;
  Position findData(const T&, int(const T&, const T&)) const;

  T& retrieve(const Position&);

  std::string toString() const;

  void sortData();

  void deleteAll();

  // ASIGNACION
  SimpleLinkedList<T>& operator=(const SimpleLinkedList<T>&);

  // SERIALIZAR Y DESERIALIZAR
  nlohmann::json toJson() const;
  void fromJson(const nlohmann::json&);
};

// IMPLEMENTACION NODO
template <class T>
SimpleLinkedList<T>::Node::Node() {}

template <class T>
SimpleLinkedList<T>::Node::Node(const T& e) {
  this->data = e;
}

template <class T>
T& SimpleLinkedList<T>::Node::getData() {
  return this->data;
}

template <class T>
typename SimpleLinkedList<T>::Position SimpleLinkedList<T>::Node::getNext()
    const {
  return this->next;
}

template <class T>
void SimpleLinkedList<T>::Node::setData(const T& e) {
  this->data = e;
}

template <class T>
void SimpleLinkedList<T>::Node::setNext(
    const typename SimpleLinkedList<T>::Position& p) {
  this->next = p;
}

// IMPLEMENTACION LISTSLLSE
template <class T>
bool SimpleLinkedList<T>::isValidPos(
    const typename SimpleLinkedList<T>::Position& p) const {
  Position aux(this->anchor);
  while (aux != nullptr) {
    if (aux == p) {
      return true;
    }
    aux = aux->getNext();
  }
  return false;
}

template <class T>
void SimpleLinkedList<T>::add(const SimpleLinkedList<T>& other) {
  Position aux(other.anchor), last(this->getLastPos()), newNode;

  while (aux != nullptr) {
    if ((newNode = new (std::nothrow) Node(aux->getData())) == nullptr) {
      throw Exception("Memoria no disponible, add");
    }

    if (last == nullptr) {
      this->anchor = newNode;
    } else {
      last->setNext(newNode);
    }

    last = newNode;
    aux = aux->getNext();
  }
}

template <class T>
void SimpleLinkedList<T>::simpleInsert(
    const typename SimpleLinkedList<T>::Position& p,
    const T& e) {
  Position newNode(new (std::nothrow) Node(e));

  if (newNode == nullptr) {
    throw Exception("Memoria no disponible");
  }

  if (p == nullptr) {  // Insertar al principio
    newNode->setNext(this->anchor);

    this->anchor = newNode;
  } else {  // Insertar en cualquier otro lugar
    newNode->setNext(p->getNext());

    p->setNext(newNode);
  }
}

template <class T>
SimpleLinkedList<T>::SimpleLinkedList() {}

template <class T>
SimpleLinkedList<T>::SimpleLinkedList(const SimpleLinkedList<T>& other) {
  this->add(other);
}

template <class T>
SimpleLinkedList<T>::~SimpleLinkedList() {
  this->deleteAll();
}

template <class T>
bool SimpleLinkedList<T>::isEmpty() const {
  return this->anchor == nullptr;
}

template <class T>
void SimpleLinkedList<T>::insertData(
    const typename SimpleLinkedList<T>::Position& p,
    const T& e) {
  if (p != nullptr and !isValidPos(p)) {
    throw Exception("Posicion invalida, insertData");
  }

  this->simpleInsert(p, e);
}

template <class T>
void SimpleLinkedList<T>::insertSortedData(const T& e) {
  Position aux(this->anchor), prevPos(nullptr);

  while (aux != nullptr and e > aux->getData()) {
    aux = (prevPos = aux)->getNext();
  }

  this->simpleInsert(prevPos, e);
}

template <class T>
void SimpleLinkedList<T>::insertSortedData(const T& e,
                                           int cmp(const T&, const T&)) {
  Position aux(this->anchor), prevPos(nullptr);

  while (aux != nullptr and cmp(e, aux->getData()) > 0) {
    aux = (prevPos = aux)->getNext();
  }

  this->simpleInsert(prevPos, e);
}

template <class T>
void SimpleLinkedList<T>::deleteData(
    const typename SimpleLinkedList<T>::Position& p) {
  if (!isValidPos(p)) {
    throw Exception("Posicion invalida, delete data");
  }

  if (p == this->anchor) {
    this->anchor = p->getNext();
  } else {
    this->getPrevPos(p)->setNext(p->getNext());
  }
  delete p;
}

template <class T>
typename SimpleLinkedList<T>::Position SimpleLinkedList<T>::getFirstPos()
    const {
  return this->anchor;
}

template <class T>
typename SimpleLinkedList<T>::Position SimpleLinkedList<T>::getLastPos() const {
  if (this->isEmpty()) {
    return nullptr;
  }

  Position aux(this->anchor);

  while (aux->getNext() != nullptr) {
    aux = aux->getNext();
  }

  return aux;
}

template <class T>
typename SimpleLinkedList<T>::Position SimpleLinkedList<T>::getPrevPos(
    const typename SimpleLinkedList<T>::Position& p) const {
  Position aux(this->anchor);

  while (aux != nullptr and aux->getNext() != p) {
    aux = aux->getNext();
  }

  return aux;
}

template <class T>
typename SimpleLinkedList<T>::Position SimpleLinkedList<T>::getNextPos(
    const typename SimpleLinkedList<T>::Position& p) const {
  return this->isValidPos(p) ? p->getNext() : nullptr;
}

template <class T>
typename SimpleLinkedList<T>::Position SimpleLinkedList<T>::findData(
    const T& e) const {
  Position aux(this->anchor);

  while (aux != nullptr and aux->getData() != e) {
    aux = aux->getNext();
  }
  return aux;
}

template <class T>
typename SimpleLinkedList<T>::Position SimpleLinkedList<T>::findData(
    const T& e,
    int cmp(const T&, const T&)) const {
  Position aux(this->anchor);

  while (aux != nullptr and cmp(aux->getData(), e) != 0) {
    aux = aux->getNext();
  }
  return aux;
}

template <class T>
T& SimpleLinkedList<T>::retrieve(
    const typename SimpleLinkedList<T>::Position& p) {
  if (!this->isValidPos(p)) {
    throw Exception("Posicion invalida, retrieve");
  }
  return p->getData();
}

template <class T>
std::string SimpleLinkedList<T>::toString() const {
  std::string result;
  Position aux(this->anchor);

  while (aux != nullptr) {
    result += aux->getData().toString() + '\n';

    aux = aux->getNext();
  }

  return result;
};

template <class T>
void SimpleLinkedList<T>::sortData() {
  // *** Pendiente
};

template <class T>
void SimpleLinkedList<T>::deleteAll() {
  Position aux;

  while (this->anchor != nullptr) {
    aux = this->anchor;

    this->anchor = aux->getNext();

    delete aux;
  }
};

template <class T>
SimpleLinkedList<T>& SimpleLinkedList<T>::operator=(
    const SimpleLinkedList<T>& other) {
  this->deleteAll();

  this->add(other);

  return *this;
}

template <class T>
nlohmann::json SimpleLinkedList<T>::toJson() const {
  Position aux(this->anchor);
  nlohmann::json js;
  js["data"] = nlohmann::json::array();

  while (aux != nullptr) {
    js["data"].push_back(aux->getData().toJson());
    aux = aux->getNext();
  }
  return js;
}

template <class T>
void SimpleLinkedList<T>::fromJson(const nlohmann::json& js) {
  this->deleteAll();        // Limpia la Lista
  Position last = nullptr;  // Tener la referencia al útlimo elemento

  for (const auto& item : js["data"]) {  // Recorre el json
    T obj;                               // Se crea el objeto
    obj.fromJson(item);                  // Se inicializa con el fromJson
    this->simpleInsert(last, obj);       // Se inserta a la lista

    // Se recorre el auxiliar
    if (last == nullptr) {
      last = this->anchor;
    } else {
      last = last->getNext();
    }
  }
}

#endif  // __SIMPLELINKEDLIST_HPP__