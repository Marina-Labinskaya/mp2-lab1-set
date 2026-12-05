// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tbitfield.cpp - Copyright (c) Гергель В.П. 07.05.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Битовое поле

#include "tbitfield.h"
#include <stdexcept>

static const int BITS_PER_ELEM = (int)(sizeof(TELEM) * 8); // 32 бита в одном элементе

TBitField::TBitField(int len)
{
  if (len < 0)
    throw std::invalid_argument("TBitField: negative length");

  BitLen = len;
  MemLen = BitLen / BITS_PER_ELEM + ((BitLen % BITS_PER_ELEM) ? 1 : 0);
  if (MemLen == 0) MemLen = 1; // для пустого поля всё равно выделяем память

  pMem = new TELEM[MemLen];
  for (int i = 0; i < MemLen; i++)
    pMem[i] = 0;
}

TBitField::TBitField(const TBitField &bf) // конструктор копирования
{
  BitLen = bf.BitLen;
  MemLen = bf.MemLen;
  pMem = new TELEM[MemLen];
  for (int i = 0; i < MemLen; i++)
    pMem[i] = bf.pMem[i];
}

TBitField::~TBitField()
{
  delete[] pMem;
  pMem = 0;
}

int TBitField::GetMemIndex(const int n) const // индекс Мем для бита n
{
  return n / BITS_PER_ELEM;
}

TELEM TBitField::GetMemMask(const int n) const // битовая маска для бита n
{
  return (TELEM)1 << (n % BITS_PER_ELEM);
}

// доступ к битам битового поля

int TBitField::GetLength(void) const // получить длину (к-во битов)
{
  return BitLen;
}

void TBitField::SetBit(const int n) // установить бит
{
  if (n < 0 || n >= BitLen)
    throw std::out_of_range("TBitField::SetBit: index out of range");

  pMem[GetMemIndex(n)] |= GetMemMask(n);
}

void TBitField::ClrBit(const int n) // очистить бит
{
  if (n < 0 || n >= BitLen)
    throw std::out_of_range("TBitField::ClrBit: index out of range");

  pMem[GetMemIndex(n)] &= ~GetMemMask(n);
}

int TBitField::GetBit(const int n) const // получить значение бита
{
  if (n < 0 || n >= BitLen)
    throw std::out_of_range("TBitField::GetBit: index out of range");

  return (pMem[GetMemIndex(n)] & GetMemMask(n)) ? 1 : 0;
}

// битовые операции

TBitField& TBitField::operator=(const TBitField &bf) // присваивание
{
  if (this == &bf)
    return *this;

  if (MemLen != bf.MemLen)
  {
    delete[] pMem;
    MemLen = bf.MemLen;
    pMem = new TELEM[MemLen];
  }
  BitLen = bf.BitLen;
  for (int i = 0; i < MemLen; i++)
    pMem[i] = bf.pMem[i];

  return *this;
}

int TBitField::operator==(const TBitField &bf) const // сравнение
{
  if (BitLen != bf.BitLen)
    return 0;
  for (int i = 0; i < MemLen; i++)
    if (pMem[i] != bf.pMem[i])
      return 0;

  return 1;
}

int TBitField::operator!=(const TBitField &bf) const // сравнение
{
  return !(*this == bf);
}

TBitField TBitField::operator|(const TBitField &bf) // операция "или"
{
  int len = (BitLen > bf.BitLen) ? BitLen : bf.BitLen;
  TBitField res(len);

  for (int i = 0; i < res.MemLen; i++)
  {
    TELEM a = (i < MemLen) ? pMem[i] : 0;
    TELEM b = (i < bf.MemLen) ? bf.pMem[i] : 0;
    res.pMem[i] = a | b;
  }

  return res;
}

TBitField TBitField::operator&(const TBitField &bf) // операция "и"
{
  int len = (BitLen > bf.BitLen) ? BitLen : bf.BitLen;
  TBitField res(len);

  for (int i = 0; i < res.MemLen; i++)
  {
    TELEM a = (i < MemLen) ? pMem[i] : 0;
    TELEM b = (i < bf.MemLen) ? bf.pMem[i] : 0;
    res.pMem[i] = a & b;
  }

  return res;
}

TBitField TBitField::operator~(void) // отрицание
{
  TBitField res(*this);

  for (int i = 0; i < MemLen; i++)
    res.pMem[i] = ~pMem[i];

  // "хвост" последнего элемента за пределами BitLen обнуляем
  int rest = BitLen % BITS_PER_ELEM;
  if (rest != 0)
    res.pMem[MemLen - 1] &= ((TELEM)1 << rest) - 1;

  return res;
}

// ввод/вывод

istream &operator>>(istream &istr, TBitField &bf) // ввод
{
  char ch;
  int pos = bf.BitLen - 1;

  for (int i = 0; i < bf.BitLen; i++)
    bf.pMem[bf.GetMemIndex(i)] = 0;

  while (pos >= 0 && istr.get(ch))
  {
    if (ch == '0' || ch == '1')
    {
      if (ch == '1')
        bf.SetBit(pos);
      pos--;
    }
    else if (!isspace((unsigned char)ch))
      break;
  }

  return istr;
}

ostream &operator<<(ostream &ostr, const TBitField &bf) // вывод
{
  for (int i = bf.GetLength() - 1; i >= 0; i--)
    ostr << bf.GetBit(i);

  return ostr;
}
