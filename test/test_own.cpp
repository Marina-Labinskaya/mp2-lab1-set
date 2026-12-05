// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// test_own.cpp - собственные тесты на базе Google Test
//
// Проверяют то, что не покрыто тестами из шаблона: переход бита через
// границу элемента массива, независимость копий, инварианты теоретико-
// множественных операций и работу классов на реальной задаче (решето
// Эратосфена).

#include "tbitfield.h"
#include "tset.h"

#include <gtest.h>

#include <stdexcept>

// ---------------------------------------------------------------- TBitField

// Биты, лежащие на границе элементов массива (в одном TELEM 32 бита),
// не должны затирать друг друга.
TEST(TBitFieldOwn, sets_bits_across_element_boundary)
{
  TBitField bf(64);

  bf.SetBit(0);
  bf.SetBit(31);
  bf.SetBit(32);
  bf.SetBit(63);

  EXPECT_EQ(1, bf.GetBit(0));
  EXPECT_EQ(1, bf.GetBit(31));
  EXPECT_EQ(1, bf.GetBit(32));
  EXPECT_EQ(1, bf.GetBit(63));

  // соседние биты остались нулевыми
  EXPECT_EQ(0, bf.GetBit(1));
  EXPECT_EQ(0, bf.GetBit(30));
  EXPECT_EQ(0, bf.GetBit(33));
  EXPECT_EQ(0, bf.GetBit(62));
}

// Сброс бита не должен задевать остальные биты того же элемента.
TEST(TBitFieldOwn, clearing_bit_keeps_neighbours)
{
  TBitField bf(32);

  bf.SetBit(5);
  bf.SetBit(6);
  bf.ClrBit(5);

  EXPECT_EQ(0, bf.GetBit(5));
  EXPECT_EQ(1, bf.GetBit(6));
}

// Копия — самостоятельный объект: изменение копии не меняет оригинал.
TEST(TBitFieldOwn, copy_is_independent)
{
  TBitField src(16);
  src.SetBit(3);

  TBitField copy(src);
  copy.SetBit(4);

  EXPECT_EQ(0, src.GetBit(4));
  EXPECT_EQ(1, copy.GetBit(4));
  EXPECT_EQ(1, copy.GetBit(3));
}

// Двойное отрицание возвращает исходное поле (в том числе потому, что
// "хвост" последнего элемента за границей BitLen обнуляется).
TEST(TBitFieldOwn, double_negation_restores_field)
{
  TBitField bf(5);   // длина не кратна 32 — самый интересный случай
  bf.SetBit(0);
  bf.SetBit(3);

  TBitField back = ~(~bf);

  EXPECT_TRUE(back == bf);
  EXPECT_EQ(5, back.GetLength());
}

// Объединение и пересечение на конкретных битах.
TEST(TBitFieldOwn, union_and_intersection)
{
  TBitField a(8), b(8);

  a.SetBit(1);
  a.SetBit(2);
  b.SetBit(2);
  b.SetBit(5);

  TBitField u = a | b;   // {1, 2, 5}
  EXPECT_EQ(1, u.GetBit(1));
  EXPECT_EQ(1, u.GetBit(2));
  EXPECT_EQ(1, u.GetBit(5));

  TBitField i = a & b;   // {2}
  EXPECT_EQ(0, i.GetBit(1));
  EXPECT_EQ(1, i.GetBit(2));
  EXPECT_EQ(0, i.GetBit(5));
}

// Выход за границы поля — исключение, а не тихая порча памяти.
TEST(TBitFieldOwn, index_out_of_range_throws)
{
  TBitField bf(10);

  EXPECT_THROW(bf.SetBit(10), std::out_of_range);
  EXPECT_THROW(bf.GetBit(-1), std::out_of_range);
}

// --------------------------------------------------------------------- TSet

// Включение и удаление элемента меняют только его.
TEST(TSetOwn, insert_and_delete_element)
{
  const int n = 10;
  TSet s(n);

  s.InsElem(4);
  EXPECT_EQ(1, s.IsMember(4));
  EXPECT_EQ(0, s.IsMember(5));

  s.DelElem(4);
  EXPECT_EQ(0, s.IsMember(4));
}

// Объединение и пересечение двух множеств.
TEST(TSetOwn, union_and_intersection_of_sets)
{
  const int n = 10;
  TSet a(n), b(n);

  a.InsElem(1);
  a.InsElem(2);
  a.InsElem(3);

  b.InsElem(3);
  b.InsElem(7);

  TSet u = a + b;   // {1, 2, 3, 7}
  EXPECT_EQ(1, u.IsMember(1));
  EXPECT_EQ(1, u.IsMember(2));
  EXPECT_EQ(1, u.IsMember(3));
  EXPECT_EQ(1, u.IsMember(7));
  EXPECT_EQ(0, u.IsMember(4));

  TSet i = a * b;   // {3}
  EXPECT_EQ(0, i.IsMember(1));
  EXPECT_EQ(1, i.IsMember(3));
  EXPECT_EQ(0, i.IsMember(7));
}

// Дополнение не выходит за пределы универсума.
TEST(TSetOwn, complement_stays_inside_universe)
{
  const int n = 5;
  TSet s(n);

  s.InsElem(1);
  s.InsElem(3);

  TSet c = ~s;      // по универсуму 0..4 -> {0, 2, 4}

  EXPECT_EQ(1, c.IsMember(0));
  EXPECT_EQ(0, c.IsMember(1));
  EXPECT_EQ(1, c.IsMember(2));
  EXPECT_EQ(0, c.IsMember(3));
  EXPECT_EQ(1, c.IsMember(4));
  EXPECT_EQ(n, c.GetMaxPower());
}

// Объединение и разность с отдельным элементом не портят исходное множество.
TEST(TSetOwn, add_and_remove_single_element_keeps_source)
{
  const int n = 8;
  TSet s(n);
  s.InsElem(2);

  TSet added = s + 5;
  EXPECT_EQ(1, added.IsMember(5));
  EXPECT_EQ(0, s.IsMember(5));   // исходное не изменилось

  TSet removed = s - 2;
  EXPECT_EQ(0, removed.IsMember(2));
  EXPECT_EQ(1, s.IsMember(2));
}

// Элемент вне универсума — исключение.
TEST(TSetOwn, element_out_of_universe_throws)
{
  TSet s(5);

  EXPECT_THROW(s.InsElem(5), std::out_of_range);
  EXPECT_THROW(s.IsMember(-1), std::out_of_range);
}

// ------------------------------------------------- Решето Эратосфена (TSet)

// Классы должны работать на реальной задаче из задания, а не только
// на отдельных операциях: находим все простые числа до 30.
TEST(TSetOwn, sieve_of_eratosthenes_finds_primes)
{
  const int n = 30;
  TSet s(n + 1);

  // заполняем универсум числами 2..n
  for (int m = 2; m <= n; m++)
    s.InsElem(m);

  // вычёркиваем кратные
  for (int m = 2; m * m <= n; m++)
    if (s.IsMember(m))
      for (int j = m * m; j <= n; j += m)
        s.DelElem(j);

  const int primes[] = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29 };
  const int primesCount = sizeof(primes) / sizeof(primes[0]);

  int found = 0;
  for (int m = 2; m <= n; m++)
    if (s.IsMember(m))
      found++;

  EXPECT_EQ(primesCount, found);

  for (int k = 0; k < primesCount; k++)
    EXPECT_EQ(1, s.IsMember(primes[k]));

  // составные не должны попасть в результат
  EXPECT_EQ(0, s.IsMember(9));
  EXPECT_EQ(0, s.IsMember(21));
  EXPECT_EQ(0, s.IsMember(27));
}
