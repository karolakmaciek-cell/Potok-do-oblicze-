# Dokumentacja wstępna projektu  

**Temat:**  
Implementacja potoku (pipeline) do wykonywania operacji na macierzach i wektorach w C++  

**Autorzy:**  
- Maciej Karolak 
- Michał Lubański
- Jakub Bałenkowski  

---

## 2. Opis założeń przyjętych przez zespół  
1. **Język i standard**  
   - C++17 (z możliwością przejścia na C++20 w kolejnych iteracjach).  
2. **Abstrakcja i rozszerzalność**  
   - Oddzielenie reprezentacji danych (macierze, wektory) od operacji na nich.  
   - Możliwość łatwego dodawania nowych operacji (dziedziczenie po klasie abstrakcyjnej `Operation`).  
3. **Bezpieczeństwo pamięci**  
   - Wykorzystanie RAII oraz `std::unique_ptr` / `std::shared_ptr` tam, gdzie to uzasadnione.  
4. **Równoległość i wydajność**  
   - Potok (pipeline) oparty o kolejkę zadań i pulę wątków (`std::thread` + `std::mutex`/`std::condition_variable`).  
   - Minimalizacja kopiowania danych (przekazywanie przez referencję lub przenoszenie).  
5. **Czytelność i jakość kodu**  
   - Stosowanie wzorców projektowych tam, gdzie to sensowne (Factory Method dla tworzenia operacji).  
   - Pokrycie krytycznych ścieżek testami jednostkowymi (Google Test lub Catch2).  

---

## 3. Planowane klasy i ich hierarchia  

Entity (abstract)
├─ Matrix
│   ├─ pola:
│   │   - size_t rows, cols
│   │   - std::vector<double> data
│   └─ metody:
│       - Matrix(size_t r, size_t c)
│       - double& operator()(size_t i, size_t j)
│       - const double& operator()(size_t i, size_t j) const
│       - size_t getRows() const
│       - size_t getCols() const
│
├─ Vector
│   ├─ pola:
│   │   - size_t length
│   │   - std::vector<double> data
│   └─ metody:
│       - Vector(size_t n)
│       - double& operator[](size_t i)
│       - const double& operator[](size_t i) const
│       - size_t size() const
│
Operation (abstract)
├─ pola:
│   - std::string name
│   - std::variant<Matrix, Vector> input1, input2 (opcjonalnie drugi operand)
│   - std::variant<Matrix, Vector> result
│
└─ metody:
    - Operation(const std::string& name)
    - virtual void execute() = 0
    - const std::string& getName() const
    - const decltype(result)& getResult() const

Konkretyzacje Operation:
├─ MatrixAddition      : public Operation  
│   └─ void execute() override  
├─ MatrixMultiplication: public Operation  
│   └─ void execute() override  
├─ MatrixTranspose     : public Operation  
│   └─ void execute() override  
├─ MatrixDeterminant   : public Operation  
│   └─ void execute() override  
├─ VectorAddition      : public Operation  
│   └─ void execute() override  
├─ VectorDotProduct    : public Operation  
│   └─ void execute() override  
└─ VectorMagnitude     : public Operation  
    └─ void execute() override

Pipeline
├─ pola:
│   - std::queue<std::shared_ptr<Operation>> taskQueue
│   - std::vector<std::thread> workers
│   - std::mutex queueMutex
│   - std::condition_variable cv
│   - bool stopFlag
│
└─ metody:
    - Pipeline(size_t numThreads)
    - void addTask(std::shared_ptr<Operation> op)
    - void start()
    - void stop()
    - void workerThreadLoop()

---

## 4. Planowany podział obowiązków w zespole  

| Osoba                | Zadania                                                                      |
|----------------------|-------------------------------------------------------------------------------|
| **Maciej Karolak**     | - Klasy `Entity`, `Matrix`, `Vector`<br>- Testy jednostkowe dla reprezentacji danych |
| **Michał Lubański**       | - Klasa abstrakcyjna `Operation` i fabryka operacji (Factory Method)<br>- Operacje na macierzach (`MatrixAddition`, `MatrixMultiplication`) |
| **Jakub Bałenkowski** | - Operacje na wektorach (`VectorAddition`, `VectorDotProduct`, `VectorMagnitude`)<br>- Implementacja `Pipeline`, wielowątkowość, synchronizacja |

---

## 5. Zestaw zadań (Issues) i kroki milowe (Milestones)

### Milestone 1: Fundamenty reprezentacji danych  
- **Issue #1:** Utworzyć klasę `Entity` (abstrakcyjna).  
- **Issue #2:** Implementacja klasy `Matrix` (+ testy).  
- **Issue #3:** Implementacja klasy `Vector` (+ testy).  
- **Milestone 1 Done:** Reprezentacja macierzy i wektorów z pokryciem testów.

### Milestone 2: Operacje na macierzach i wektorach  
- **Issue #4:** Klasa `Operation` (interfejs, pola wspólne).  
- **Issue #5:** `MatrixAddition` + testy.  
- **Issue #6:** `MatrixMultiplication` + testy.  
- **Issue #7:** `VectorAddition`, `VectorDotProduct`, `VectorMagnitude` + testy.  
- **Milestone 2 Done:** Podstawowe operacje zaimplementowane i przetestowane.

### Milestone 3: Potok i wielowątkowość  
- **Issue #8:** Projekt klasy `Pipeline` (kolejka, synchronizacja).  
- **Issue #9:** Implementacja i testy `Pipeline` z wielowątkowością.  
- **Issue #10:** Integracja operacji z potokiem (przykładowy scenariusz).  
- **Milestone 3 Done:** Pełny pipeline operacji z uruchomionymi wątkami.

### Dodatkowe zadania (opcjonalne)  
- **Issue #11:** `MatrixTranspose` i `MatrixDeterminant` + testy.  
- **Issue #12:** Obsługa wyjątków i walidacja wymiarów.  
- **Issue #13:** Optymalizacje wydajności (przenoszenie, cache-friendly layout).  