# Projekt: Potok obliczeń na macierzach i wektorach

## 1. Imiona i nazwiska autorów oraz temat projektu

- **Maciej Karolak**
- **Michał Lubański**
- **Jakub Bałenkowski**

**Temat projektu:** Implementacja potoku obliczeń działającego na macierzach i wektorach w C++.

## 2. Opis założeń przyjętych przez zespół

1. **Język i standard:** C++17 (lub nowszy) z wykorzystaniem nowoczesnych mechanizmów zarządzania zasobami (RAII).  
2. **Reprezentacja danych:** Klasy `Vector` i `Matrix` przechowujące dane w bezpieczny sposób, z możliwością dynamicznej alokacji i zwalniania pamięci.  
3. **Architektura potoku:** Potok operacji (`Operation Pipeline`) umożliwiający sekwencyjne przetwarzanie operandów (macierzy/wektorów) poprzez łańcuch obiektów operacji.  
4. **Rozszerzalność:** Możliwość dodawania nowych operacji (np. dodawanie, mnożenie, transpozycja) bez modyfikacji istniejących klas potoku.  
5. **Testowalność:** Przygotowanie testów jednostkowych dla kluczowych komponentów.

## 3. Planowane klasy i ich relacje

### 3.1. Hierarchia klas

```plaintext
             +----------------+
             |  BaseOperand   |
             +----------------+
                     ^
         +-----------+-----------+
         |                       |
   +-----------+           +-----------+
   |  Vector   |           |  Matrix   |
   +-----------+           +-----------+

             +----------------+
             |  Operation     |
             +----------------+
                     |
   +--------+--------+---------+-------+
   |        |                  |       |
+--------+ +--------+      +--------+ +---------+
| AddOp  | | MulOp  |  ... | TransOp | | CustomOp |
+--------+ +--------+      +--------+ +---------+

              +----------------------+
              | OperationPipeline    |
              +----------------------+
```plaintext

## 3.2 Opis Klas

### Klasa `BaseOperand`
- **Opis:** Abstrakcyjna klasa bazowa dla operandów (wektorów i macierzy).
- **Pola:**
  - `size_t rows, cols;`
- **Metody:**
  - `virtual void print(std::ostream& os) const = 0;` - Wirtualna metoda do wypisywania zawartości operandu do strumienia.
  - `virtual ~BaseOperand();` - Wirtualny destruktor.

### Klasa `Vector : public BaseOperand`
- **Opis:** Klasa reprezentująca wektor. Dziedziczy po `BaseOperand`.
- **Pola:**
  - `std::vector<double> data;` - Wektor przechowujący elementy typu `double`.
- **Metody:**
  - `Vector(size_t size);` - Konstruktor tworzący wektor o podanym rozmiarze.
  - `double& operator[](size_t i);` - Operator dostępu do elementu wektora za pomocą indeksu.
  - `size_t size() const;` - Metoda zwracająca rozmiar wektora.
  - `void print(std::ostream& os) const override;` - Implementacja metody `print` dla wektora.

### Klasa `Matrix : public BaseOperand`
- **Opis:** Klasa reprezentująca macierz. Dziedziczy po `BaseOperand`.
- **Pola:**
  - `std::vector<std::vector<double>> data;` - Dwuwymiarowy wektor przechowujący elementy macierzy typu `double`.
- **Metody:**
  - `Matrix(size_t rows, size_t cols);` - Konstruktor tworzący macierz o podanej liczbie wierszy i kolumn.
  - `double& at(size_t i, size_t j);` - Metoda dostępu do elementu macierzy na pozycji `(i, j)`.
  - `std::pair<size_t,size_t> size() const;` - Metoda zwracająca parę reprezentującą wymiary macierzy (liczba wierszy, liczba kolumn).
  - `void print(std::ostream& os) const override;` - Implementacja metody `print` dla macierzy.

### Klasa `Operation`
- **Opis:** Abstrakcyjna klasa bazowa dla operacji wykonywanych na operandach. Implementuje wzorzec łańcucha odpowiedzialności (Chain of Responsibility).
- **Pola:**
  - `std::shared_ptr<Operation> next;` - Wskaźnik na następną operację w łańcuchu.
- **Metody:**
  - `virtual std::unique_ptr<BaseOperand> execute(const BaseOperand& input) const = 0;` - Wirtualna metoda wykonująca operację na danym operandzie.
  - `void setNext(std::shared_ptr<Operation> nextOp);` - Metoda ustawiająca następną operację w łańcuchu.
  - `virtual ~Operation();` - Wirtualny destruktor.

### Przykładowe operacje (`AddOp`, `MulOp`, `TransOp`)
- **Opis:** Konkretne klasy operacji, które dziedziczą po klasie `Operation` i implementują metodę `execute(...)`, wykonując odpowiednie przekształcenia (dodawanie, mnożenie, transpozycja itp.). Szczegóły implementacji tych klas zostaną dodane w dalszej części dokumentacji.

### Klasa `OperationPipeline`
- **Opis:** Klasa zarządzająca sekwencją operacji do wykonania na operandzie.
- **Pola:**
  - `std::shared_ptr<Operation> head;` - Wskaźnik na pierwszą operację w łańcuchu (głowę potoku).
- **Metody:**
  - `void addOperation(std::shared_ptr<Operation> op);` - Metoda dodająca operację na koniec potoku.
  - `std::unique_ptr<BaseOperand> run(const BaseOperand& input) const;` - Metoda uruchamiająca potok operacji na danym operandzie wejściowym.

## 4. Podział Obowiązków w Zespole

- **Maciej Karolak:**
  - Implementacja klas `Vector` i `Matrix` oraz podstawowych testów dla operandów.
- **Michał Lubański:**
  - Projekt i implementacja klas dziedziczących po `Operation` (dodawanie, mnożenie, transpozycja).
- **Jakub Bałenkowski:**
  - Implementacja i testy dla `OperationPipeline`, integracja modułów oraz dokumentacja techniczna.

## 5. Zestaw Zadań (Issues) i Kamienie Milowe (Milestones)

### Milestone 1: Podstawowa struktura operandów
- **#1**: Utworzyć klasę `BaseOperand`, `Vector`, `Matrix`
- **#2**: Napisać podstawowe testy jednostkowe dla `Vector` i `Matrix`

### Milestone 2: Podstawowe operacje matematyczne
- **#3**: Zaimplementować interfejs `Operation`
- **#4**: Utworzyć `AddOp` i `MulOp`
- **#5**: Napisać testy jednostkowe dla `AddOp` i `MulOp`

### Milestone 3: Pipeline i integracja
- **#6**: Implementacja `OperationPipeline` i metody `run()`
- **#7**: Integracja wszystkich modułów i end-to-end test

### Milestone 4: Pierwsza wersja demo
- **#8**: Przygotować prosty program demo wypisujący powitanie ("Witaj w symulatorze")
- **#9**: Dokumentacja i przegląd kodu przed wersją alpha