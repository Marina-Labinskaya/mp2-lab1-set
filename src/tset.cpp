// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tset.cpp - Copyright (c) Гергель В.П. 04.10.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Множество - реализация через битовые поля

#include "tset.h"
#include <stdexcept>

TSet::TSet(int mp) : MaxPower(mp), BitField(mp)
{
}

// конструктор копирования
TSet::TSet(const TSet &s) : MaxPower(s.MaxPower), BitField(s.BitField)
{
}

// конструктор преобразования типа
TSet::TSet(const TBitField &bf) : MaxPower(bf.GetLength()), BitField(bf)
{
}

// преобразование типа к битовому полю
TSet::operator TBitField()
{
  return BitField;
}

int TSet::GetMaxPower(void) const // максимальная мощность множества
{
  return MaxPower;
}

void TSet::InsElem(const int Elem) // включить элемент в множество
{
  if (Elem < 0 || Elem >= MaxPower)
    throw std::out_of_range("TSet::InsElem: element out of universe");

  BitField.SetBit(Elem);
}

void TSet::DelElem(const int Elem) // удалить элемент из множества
{
  if (Elem < 0 || Elem >= MaxPower)
    throw std::out_of_range("TSet::DelElem: element out of universe");

  BitField.ClrBit(Elem);
}

int TSet::IsMember(const int Elem) const // проверить наличие элемента
{
  if (Elem < 0 || Elem >= MaxPower)
    throw std::out_of_range("TSet::IsMember: element out of universe");

  return BitField.GetBit(Elem);
}

// теоретико-множественные операции

int TSet::operator==(const TSet &s) const // сравнение
{
  if (MaxPower != s.MaxPower)
    return 0;

  return BitField == s.BitField;
}

int TSet::operator!=(const TSet &s) const // сравнение
{
  return !(*this == s);
}

TSet& TSet::operator=(const TSet &s) // присваивание
{
  if (this == &s)
    return *this;

  MaxPower = s.MaxPower;
  BitField = s.BitField;

  return *this;
}

TSet TSet::operator+(const int Elem) // объединение с элементом
{
  TSet res(*this);
  res.InsElem(Elem);

  return res;
}

TSet TSet::operator-(const int Elem) // разность с элементом
{
  TSet res(*this);
  res.DelElem(Elem);

  return res;
}

TSet TSet::operator+(const TSet &s) // объединение
{
  int mp = (MaxPower > s.MaxPower) ? MaxPower : s.MaxPower;
  TSet res(mp);
  res.BitField = BitField | s.BitField;

  return res;
}

TSet TSet::operator*(const TSet &s) // пересечение
{
  int mp = (MaxPower > s.MaxPower) ? MaxPower : s.MaxPower;
  TSet res(mp);
  res.BitField = BitField & s.BitField;

  return res;
}

TSet TSet::operator~(void) // дополнение
{
  TSet res(*this);
  res.BitField = ~BitField;

  return res;
}

// ввод/вывод

istream &operator>>(istream &istr, TSet &s) // ввод
{
  int elem;
  for (int i = 0; i < s.MaxPower; i++)
    s.BitField.ClrBit(i);

  while (istr >> elem)
  {
    if (elem >= 0 && elem < s.MaxPower)
      s.InsElem(elem);
    else
      break;
  }

  return istr;
}

ostream &operator<<(ostream &ostr, const TSet &s) // вывод
{
  ostr << "{ ";
  for (int i = 0; i < s.MaxPower; i++)
    if (s.IsMember(i))
      ostr << i << " ";
  ostr << "}";

  return ostr;
}
