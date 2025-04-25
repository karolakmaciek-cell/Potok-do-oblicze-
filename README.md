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
