 #pragma once

#include <exception>
#include <iostream>
#include <utility>

namespace bmstu
{
template <typename T>
class stack
{
public:
  stack() = default;     // конструктор
  ~stack() { clear(); }  // диструктор

  bool empty() const noexcept { return size_ == 0; }  // пуст ли

  size_t size() const noexcept { return size_; }  // размер

  template <typename... Args>
  void emplace(Args&&... args)
  {
    T* new_data = get_new();
    new (&new_data[size_]) T(std::forward<Args>(args)...);  
    operator delete(data_);   // вызываем оператор очищающий память
    data_ = new_data;  // в ранее очищенную дату закидываем новую дату
    size_++;
  }

  void clear() noexcept
  {
    for (size_t i = 0; i < size_; ++i)  // проходимся по стеку

    {
      T* ptr = &data_[i];   // обращаемся к элементу
      ptr->~T();       // вызывыаем диструктор
    }
    operator delete(data_);   // очищаем память
    data_ = nullptr;  // значение даты - пустой указатель
    size_ = 0;
  }

  void push(const T& value)
  {
    emplace(value);
  }  // метот эмплейс позволяет создать новый элемент в контейнере

  void push(T&& value)
  {
    emplace(std::move(value));
  }  // используя мув мы перемещаем элементы, а не копируем их, это быстрее

  void pop()
  {
    if (empty())
    {
      throw std::underflow_error("Stack is empty");  
	  // исключительная ситуация, если стек пустой
    }
    data_[size_ - 1].~T();// обращаемся к последнему элементу стека и вызываем диструктор
    --size_;
  }

  T& top()  // для рвалью
  {
    if (empty())
    {
      throw std::underflow_error("Stack is empty");  
	  // исключительная ситуация, если стек пустой
    }
    else
    {
      return data_[size_ - 1];  
	  // возвращаем последний элемент стека
    }
  }

  const T& top() const  // для лвалью
  {
    if (empty())
    {
      throw std::underflow_error("Stack is empty");  
	  // исключительная ситуация, если стек пустой
    }
    else
    {
      return data_[size_ - 1];
    }
  }

private:
  T* data_ = nullptr;   // по умолчанию стек пуст
  size_t size_ = 0;   // размер стека так же нулевой

  T* get_new()
  {
    T* new_data = (T*)(operator new(sizeof(T) *(size_ + 1)));
    for (size_t i = 0; i < size_; i++)  // пробегаемся по стеку
    {
      new (&new_data[i]) T(std::move(data_[i]));  // перемещаем элемент из даты в нью дату
      data_[i].~T();  // вызываем диструктор к элементу даты
    }
    return new_data;
  }
};
}  // namespace bmstu
