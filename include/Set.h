/** -*- mode: c++ -*-
 * @file   Set.h
 * @brief Declaration and implementation of the class Set
 */
#ifndef SET_H
#define SET_H

#include <iostream>
#include <ostream>

template <typename T>
class Set
{

public:
  /**
   * Construct an empty set {}
   */
  Set() : list(nullptr) {}

  /**
   * Construct a singleton {x}
   */
  Set(T x) : list(new Node(x, nullptr)) {}

  /**
   * Copy constructor
   */
  Set(const Set &other) : list(nullptr) { *this = other; }

  /**
   * Remove all elements from the set (i.e. make it empty)
   */
  void clear()
  {
    delete list;
    list = nullptr;
  }

  ~Set()
  {
    clear();
  }

  bool isEmpty() const
  {
    return list == nullptr;
  }

  /**
   * Send all elements to an output stream.
   */
  std::ostream &flush(std::ostream &out) const
  {
    out << "{";
    Node *current = list;
    bool first = true;

    while (current != nullptr)
    {
      if (!first)
      {
        out << ", ";
      }
      out << current->getValue();
      current = current->getNext();
      first = false;
    }
    out << "}";
    return out;
  }

  /**
   * Check if a T belongs to the set
   */
  bool contains(T x) const
  {
    Node *current = list;
    while (current != nullptr)
    {
      if (current->getValue() == x)
      {
        return true;
      }
      current = current->getNext();
    }
    return false;
  }

  /**
   * Check inclusion
   */
  bool isSubsetOf(const Set &other) const
  {
    Node *current = list;
    while (current != nullptr)
    {
      if (!other.contains(current->getValue()))
      {
        return false;
      }
      current = current->getNext();
    }
    return true;
  }

  /**
   * Insert an element in the set (if not already present)
   */
  void insert(T x)
  {
    if (!contains(x))
    {
      list = new Node(x, list);
    }
  }

  /**
   * Remove an element from the set
   */
  void remove(T x)
  {
    list = remove(list, x);
  }

  /**
   * Insert all elements into another set
   */
  void insertInto(Set &other) const
  {
    Node *current = list;
    while (current != nullptr)
    {
      other.insert(current->getValue());
      current = current->getNext();
    }
  }

  /**
   * Remove this set from another set (i.e., other=other-this).
   */
  void removeFrom(Set &other) const
  {
    Node *current = list;
    while (current != nullptr)
    {
      other.remove(current->getValue());
      current = current->getNext();
    }
  }

  /**
   * Assigment operator
   */
  Set &operator=(const Set &other)
  {
    if (this != &other)
    {
      clear();

      Node *current = other.list;
      while (current != nullptr)
      {
        insert(current->getValue()); // Insert no início, então inverte a ordem
        current = current->getNext();
      }
    }
    return *this;
  }

  /**
   * @brief Compute the image of a set by a function
   */
  template <typename U>
  friend Set<U> image(const Set<U> &set, U (*function)(U));

private:
  class Node
  {
  public:
    Node(T value, Node *next = nullptr) : value(value), next(next) {}

    ~Node()
    {
      delete next;
    }

    T getValue() const
    {
      return value;
    }

    Node *getNext() const
    {
      return next;
    }

    void setNext(Node *next)
    {
      this->next = next;
    }

  private:
    T value;
    Node *next;
  };

  Node *list;

  /**
   * Recursive method to remove the first occurence of a T from a linked list
   */
  static Node *remove(Node *list, T x)
  {
    if (list == nullptr)
    {
      return nullptr;
    }

    if (list->getValue() == x)
    {
      Node *next = list->getNext();
      list->setNext(nullptr);
      delete list;
      return next;
    }

    list->setNext(remove(list->getNext(), x));
    return list;
  }
};

/**
 * Implementation of the image function
 */
template <typename T>
Set<T> image(const Set<T> &set, T (*function)(T))
{
  Set<T> result;
  typename Set<T>::Node *current = set.list;

  while (current != nullptr)
  {
    result.insert(function(current->getValue()));
    current = current->getNext();
  }
  return result;
}

template <typename T>
std::ostream &operator<<(std::ostream &out, const Set<T> &set)
{
  return set.flush(out);
}

#endif // SET_H