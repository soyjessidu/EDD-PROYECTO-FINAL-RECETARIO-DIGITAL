#ifndef __DOUBLELINKEDLIST_H__
#define __DOUBLELINKEDLIST_H__

#include <exception>
#include <sstream>
#include <string>

#include "../lib/json.hpp"

// LISTA DOBLEMENTE LIGADA CIRCULAR CON ENCABEZADO DUMMY (LDLCCEDummy)

// DEFINICION
template <class T>
class DoubleLinkedList {
  class Node;

 public:
  typedef Node* Position;

  class Exception : public std::exception {
   private:
    std::string msg;

   public:
    // CONSTRUCTORES
    Exception() noexcept : msg("Error indefinido") {}
    Exception(const Exception& ex) noexcept : msg(ex.msg) {}
    Exception(const std::string& m) : msg(m) {}

    // OPERADORES DE ASIGNACION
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
  class Node {
   private:
    T* dataPtr = nullptr;
    Position prev = nullptr;
    Position next = nullptr;

   public:
    class Exception
        : public DoubleLinkedList<T>::Exception {  // CLASE EXCEPCION
      using DoubleLinkedList<T>::Exception::Exception;
    };

    // CONSTRUCTORES NODE
    Node();
    Node(const T&);

    // DESTRUCTOR NODE
    ~Node();

    // GETTERS NODE
    T* getDataPtr();
    T& getData();
    Position getPrev() const;
    Position getNext() const;

    // SETTERS NODE
    void setDataPtr(T*);
    void setData(const T&);
    void setPrev(const Position&);
    void setNext(const Position&);
  };
  Position header = nullptr;  // ENCABEZADO
  int size = 0;               // TAMANO DE LA LISTA

  // FUNCIONES PRIVADAS DLL
  bool isValidPos(const Position&) const;
  void add(const DoubleLinkedList<T>&);
  void swapPtr(const Position&, const Position&);

  void quickSort(const Position&, const Position&);
  void quickSort(const Position&, const Position&, int(const T&, const T&));

 public:
  // CONSTRUCTORES DLL
  DoubleLinkedList();
  DoubleLinkedList(const DoubleLinkedList<T>&);

  // DESTRUCTOR DLL
  ~DoubleLinkedList();

  // FUNCIONES DLL
  bool isEmpty() const;
  void deleteAll();

  void insertData(const Position&, const T&);
  void deleteData(const Position&);

  Position getFirstPos() const;
  Position getLastPos() const;
  Position getPrevPos(const Position&) const;
  Position getNextPos(const Position&) const;
  int getSize() const;

  Position findData(const T&) const;
  Position findData(const T&, int(const T&, const T&)) const;

  void sortData();
  void sortData(int(const T&, const T&));

  T& retrieve(const Position&);

  void quickSort();
  void quickSort(int(const T&, const T&));

  // TO STRING DLL
  std::string toString() const;
  std::string toString(std::string(const T&)) const;
  std::string toString(const T&, int(const T&, const T&)) const;

  // ASINGACION DLL
  DoubleLinkedList<T>& operator=(const DoubleLinkedList<T>&);

  // SERIALIZADO Y DESERIALIZADO DLL
  std::string serialize(const char& delim = '#') const;
  void deserialize(const std::string&, const char& delim = '#');

  nlohmann::json toJson() const;
  void fromJson(const nlohmann::json&);
};

// IMPLEMENTACION DEL NODO

// CONSTRUCTORES NODE
template <class T>
DoubleLinkedList<T>::Node::Node() {}

template <class T>
DoubleLinkedList<T>::Node::Node(const T& e) : dataPtr(new T(e)) {
  if (this->dataPtr == nullptr) {
    throw Exception("Memoria no disponible, Node");
  }
}

// DESTRUCTOR NODE
template <class T>
DoubleLinkedList<T>::Node::~Node() {
  delete this->dataPtr;
}

// GETTERS NODE
template <class T>
T* DoubleLinkedList<T>::Node::getDataPtr() {
  return this->dataPtr;
}

template <class T>
T& DoubleLinkedList<T>::Node::getData() {
  if (this->dataPtr == nullptr) {
    throw Exception("Data inexistente, getData");
  }
  return *this->dataPtr;
}

template <class T>
typename DoubleLinkedList<T>::Position DoubleLinkedList<T>::Node::getPrev()
    const {
  return this->prev;
}

template <class T>
typename DoubleLinkedList<T>::Position DoubleLinkedList<T>::Node::getNext()
    const {
  return this->next;
}

// SETTERS NODE
template <class T>
void DoubleLinkedList<T>::Node::setDataPtr(T* p) {
  this->dataPtr = p;
}

template <class T>
void DoubleLinkedList<T>::Node::setData(const T& e) {
  if (this->dataPtr == nullptr) {
    if ((this->dataPtr = new T(e)) == nullptr) {
      throw Exception("Memoria no disponible, setData");
    }
  } else {
    *this->dataPtr = e;
  }
}

template <class T>
void DoubleLinkedList<T>::Node::setPrev(
    const typename DoubleLinkedList<T>::Position& p) {
  this->prev = p;
}

template <class T>
void DoubleLinkedList<T>::Node::setNext(
    const typename DoubleLinkedList<T>::Position& p) {
  this->next = p;
}

// IMPLEMENTACION DE LA DOUBLELINKEDLIST

// FUNCIONES PRIVADAS DLL
template <class T>
bool DoubleLinkedList<T>::isValidPos(
    const typename DoubleLinkedList<T>::Position& p) const {
  Position aux(this->header->getNext());

  while (aux != header) {
    if (aux == p) {
      return true;
    }
    aux = aux->getNext();
  }
  return false;
}

template <class T>
void DoubleLinkedList<T>::add(const DoubleLinkedList<T>& other) {
  Position aux(other.header->getNext()), newNode;

  while (aux != other.header) {
    if ((newNode = new Node(aux->getData())) == nullptr) {
      throw Exception("Memoria no disponible, add");
    }

    newNode->setPrev(this->header->getPrev());
    newNode->setNext(header);

    this->header->getPrev()->setNext(newNode);
    this->header->setPrev(newNode);

    aux = aux->getNext();
    this->size++;  // Incrementar el tamano de la lista
  }
}

template <class T>
void DoubleLinkedList<T>::swapPtr(const Position& a, const Position& b) {
  if (a != b) {
    T* aux(a->getDataPtr());
    a->setDataPtr(b->getDataPtr());
    b->setDataPtr(aux);
  }
}

template <class T>
void DoubleLinkedList<T>::quickSort() {
  this->quickSort(this->getFirstPos(), this->getLastPos());
}

template <class T>
void DoubleLinkedList<T>::quickSort(const Position& leftEdge,
                                    const Position& rightEdge) {
  if (leftEdge == rightEdge) {
    return;
  }

  if (leftEdge->getNext() == rightEdge) {  // solo 2 elementos
    if (leftEdge->getData() > rightEdge->getData()) {
      this->swapPtr(leftEdge, rightEdge);
    }
    return;
  }

  Position i(leftEdge), j(rightEdge);

  while (i != j) {
    while (i != j and i->getData() <= rightEdge->getData()) {
      i = i->getNext();
    }

    while (i != j and j->getData() >= rightEdge->getData()) {
      j = j->getPrev();
    }

    if (i != j) {
      this->swapPtr(i, j);
    }
  }

  if (i != rightEdge) {
    this->swapPtr(i, rightEdge);
  }

  // Divide y venceras
  if (i != leftEdge) {
    this->quickSort(leftEdge, i->getPrev());
  }

  if (i != rightEdge) {
    this->quickSort(i->getNext(), rightEdge);
  }
}

template <class T>
void DoubleLinkedList<T>::quickSort(int cmp(const T&, const T&)) {
  this->quickSort(this->getFirstPos(), this->getLastPos(), cmp);
}

template <class T>
void DoubleLinkedList<T>::quickSort(const Position& leftEdge,
                                    const Position& rightEdge,
                                    int cmp(const T&, const T&)) {
  if (leftEdge == rightEdge) {
    return;
  }

  if (leftEdge->getNext() == rightEdge) {  // solo 2 elementos
    if (cmp(leftEdge->getData(), rightEdge->getData()) == 1) {
      this->swapPtr(leftEdge, rightEdge);
    }
    return;
  }

  Position i(leftEdge), j(rightEdge);

  while (i != j) {
    while (i != j and cmp(i->getData(), rightEdge->getData()) <= 0) {
      i = i->getNext();
    }

    while (i != j and cmp(j->getData(), rightEdge->getData()) >= 0) {
      j = j->getPrev();
    }

    if (i != j) {
      this->swapPtr(i, j);
    }
  }

  if (i != rightEdge) {
    this->swapPtr(i, rightEdge);
  }

  // Divide y venceras
  if (i != leftEdge) {
    this->quickSort(leftEdge, i->getPrev(), cmp);
  }

  if (i != rightEdge) {
    this->quickSort(i->getNext(), rightEdge, cmp);
  }
}

// CONSTRUCTORES DLL
template <class T>
DoubleLinkedList<T>::DoubleLinkedList() : header(new Node) {
  if (this->header == nullptr) {
    throw Exception("Memoria no disponible, DoubleLinkedList");
  }
  this->header->setPrev(this->header);
  this->header->setNext(this->header);
}

template <class T>
DoubleLinkedList<T>::DoubleLinkedList(const DoubleLinkedList<T>& other) {
  this->add(other);
}

// DESTRUCTOR DLL
template <class T>
DoubleLinkedList<T>::~DoubleLinkedList() {
  this->deleteAll();
  delete this->header;
}

// FUNCIONES DLL
template <class T>
bool DoubleLinkedList<T>::isEmpty() const {
  return this->header->getNext() == this->header;
}

template <class T>
void DoubleLinkedList<T>::deleteAll() {
  Position aux;

  while (this->header->getNext() != header) {
    aux = this->header->getNext();
    this->header->setNext(aux->getNext());
    delete aux;
  }
  header->setPrev(header);
  this->size = 0;  // Resetear el tamano de la lista
}

template <class T>
void DoubleLinkedList<T>::insertData(
    const typename DoubleLinkedList<T>::Position& p,
    const T& e) {
  if (p != nullptr and !isValidPos(p)) {
    throw Exception("Posicion invalida, insertData");
  }

  Position newNode;

  try {
    if ((newNode = new Node(e)) == nullptr) {
      throw Exception("Memoria no disponible, InsertData");
    }
  } catch (const typename DoubleLinkedList<T>::Node::Exception& ex) {
    throw Exception(ex.what());
  }

  Position insPos(p == nullptr ? this->header : p);

  newNode->setPrev(insPos);
  newNode->setNext(insPos->getNext());

  insPos->getNext()->setPrev(newNode);
  insPos->setNext(newNode);
  // Elemento añadido
  this->size++;  // Incrementar el tamano de la lista
}

template <class T>
void DoubleLinkedList<T>::deleteData(
    const typename DoubleLinkedList<T>::Position& p) {
  if (!isValidPos(p)) {
    throw Exception("Posicion invalida, deleteData");
  }

  p->getPrev()->setNext(p->getNext());
  p->getNext()->setPrev(p->getPrev());

  delete p;
  // Elemento Eliminado
  this->size--;  // Disminuir el tamano de la lista
}

template <class T>
typename DoubleLinkedList<T>::Position DoubleLinkedList<T>::getFirstPos()
    const {
  return this->isEmpty() ? nullptr : this->header->getNext();
}

template <class T>
typename DoubleLinkedList<T>::Position DoubleLinkedList<T>::getLastPos() const {
  return this->isEmpty() ? nullptr : this->header->getPrev();
}

template <class T>
typename DoubleLinkedList<T>::Position DoubleLinkedList<T>::getPrevPos(
    const typename DoubleLinkedList<T>::Position& p) const {
  return (p == this->header->getNext() or !this->isValidPos(p)) ? nullptr
                                                                : p->getPrev();
}

template <class T>
typename DoubleLinkedList<T>::Position DoubleLinkedList<T>::getNextPos(
    const typename DoubleLinkedList<T>::Position& p) const {
  return (p == this->header->getPrev() or !this->isValidPos(p)) ? nullptr
                                                                : p->getNext();
}

template <class T>
int DoubleLinkedList<T>::getSize() const {
  return this->size;
}

template <class T>
typename DoubleLinkedList<T>::Position DoubleLinkedList<T>::findData(
    const T& e) const {
  Position aux(this->header->getNext());

  while (aux != header) {
    if (aux->getData() == e) {
      return aux;
    }
    aux = aux->getNext();
  }
  return nullptr;
}

template <class T>
typename DoubleLinkedList<T>::Position DoubleLinkedList<T>::findData(
    const T& e,
    int cmp(const T&, const T&)) const {
  Position aux(this->header->getNext());

  while (aux != header) {
    if (cmp(aux->getData(), e) == 0) {
      return aux;
    }
    aux = aux->getNext();
  }
  return nullptr;
}

template <class T>
void DoubleLinkedList<T>::sortData() {
  this->quickSort(this->header->getNext(), this->header->getPrev());
}

template <class T>
void DoubleLinkedList<T>::sortData(int cmp(const T&, const T&)) {
  this->quickSort(this->header->getNext(), this->header->getPrev(), cmp);
}

template <class T>
T& DoubleLinkedList<T>::retrieve(
    const typename DoubleLinkedList<T>::Position& p) {
  if (!this->isValidPos(p)) {
    throw Exception("Posicion invalida, retrieve");
  }
  return p->getData();
}

// TO STRING DLL
template <class T>
std::string DoubleLinkedList<T>::toString() const {
  std::string result;
  Position aux(this->header->getNext());

  while (aux != header) {
    result += aux->getData().toString() + '\n';
    result += "----------------";

    aux = aux->getNext();
  }

  return result;
};

template <class T>
std::string DoubleLinkedList<T>::toString(std::string tS(const T&)) const {
  std::string result;
  Position aux(this->header->getNext());

  while (aux != header) {
    result += tS(aux->getData()) + '\n';
    aux = aux->getNext();
  }
  return result;
};

template <class T>
std::string DoubleLinkedList<T>::toString(const T& e,
                                          int cmp(const T&, const T&)) const {
  std::string result;
  Position aux(this->header->getNext());

  while (aux != header) {
    if (cmp(aux->getData(), e) == 0) {
      result += aux->getData().toString() + '\n';
      result += "----------------";
    }
    aux = aux->getNext();
  }
  return result;
}

// ASIGNACION DLL
template <class T>
DoubleLinkedList<T>& DoubleLinkedList<T>::operator=(
    const DoubleLinkedList<T>& other) {
  this->deleteAll();

  this->add(other);
  return *this;
}

// SERIALIZADO Y DESERIALIZADO DLL
template <class T>
std::string DoubleLinkedList<T>::serialize(const char& delim) const {
  std::string result;
  Position aux(this->header->getNext());

  while (aux != this->header) {
    result += aux->getData().serialize() + delim;
    aux = aux->getNext();
  }
  return result;
}

template <class T>
void DoubleLinkedList<T>::deserialize(const std::string& str,
                                      const char& delim) {
  std::stringstream mySStr(str);
  std::string myStr;
  T myObj;
  Position newNode;

  this->deleteAll();

  while (!mySStr.eof()) {
    getline(mySStr, myStr, delim);

    if (!myStr.empty()) {
      myObj.deserialize(myStr);

      try {
        if ((newNode = new (std::nothrow) Node(myObj)) == nullptr) {
          throw Exception("Memoria no disponible, deserialize");
        }
      } catch (const typename Node::Exception& ex) {
        throw Exception(ex.what());
      }

      newNode->setPrev(this->header->getPrev());
      newNode->setNext(this->header);

      this->header->getPrev()->setNext(newNode);
      this->header->setPrev(newNode);

      this->size++;  // Incrementar el tamano de la lista
    }
  }
}

template <class T>
nlohmann::json DoubleLinkedList<T>::toJson() const {
  nlohmann::json js;
  js["data"] = nlohmann::json::array();

  Position aux(this->getFirstPos());

  while (aux != this->header) {
    js["data"].push_back(aux->getData().toJson());
    aux = aux->getNext();
  }

  return js;
}

template <class T>
void DoubleLinkedList<T>::fromJson(const nlohmann::json& js) {
  if (js.empty())
    return;

  this->deleteAll();
  T obj;
  for (const auto& data : js) {
    obj.fromJson(data);
    this->insertData(this->getLastPos(), obj);
  }
}

#endif  // __DOUBLELINKEDLIST_H__