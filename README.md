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

Poniższy opis klasyfikacji przedstawia podstawową hierarchię i zależności między klasami.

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

### 3.2. Opis klas

#### Klasa `BaseOperand`
- **Pola:**
  - `size_t rows, cols;`  
- **Metody:**
  - `virtual void print(std::ostream& os) const = 0;`  
  - `virtual ~BaseOperand();`

#### Klasa `Vector : public BaseOperand`
- **Pola:**
  - `std::vector<double> data;`  
- **Metody:**
  - `Vector(size_t size);`  
  - `double& operator[](size_t i);`  
  - `size_t size() const;`  
  - `void print(std::ostream& os) const override;`

#### Klasa `Matrix : public BaseOperand`
- **Pola:**
  - `std::vector<std::vector<double>> data;`  
- **Metody:**
  - `Matrix(size_t rows, size_t cols);`  
  - `double& at(size_t i, size_t j);`  
  - `std::pair<size_t,size_t> size() const;`  
  - `void print(std::ostream& os) const override;`

#### Klasa `Operation`
- **Pola:**
  - `std::shared_ptr<Operation> next;`  
- **Metody:**
  - `virtual std::unique_ptr<BaseOperand> execute(const BaseOperand& input) const = 0;`  
  - `void setNext(std::shared_ptr<Operation> nextOp);`  
  - `virtual ~Operation();`

#### Przykładowe operacje (`AddOp`, `MulOp`, `TransOp`)
- **Dziedziczą** po `Operation` i implementują metodę `execute(...)`, wykonując odpowiednie przekształcenie.

#### Klasa `OperationPipeline`
- **Pola:**
  - `std::shared_ptr<Operation> head;`  
- **Metody:**
  - `void addOperation(std::shared_ptr<Operation> op);`  
  - `std::unique_ptr<BaseOperand> run(const BaseOperand& input) const;`

## 4. Podział obowiązków w zespole

## 5. Zestaw zadań (Issues) i Milestones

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

