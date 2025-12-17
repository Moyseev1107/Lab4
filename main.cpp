#include <iostream>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <locale>


template<typename T>
class Element {
public:
    T data;
    Element* next;
    Element* prev; 

    
    Element(const T& value) : data(value), next(nullptr), prev(nullptr) {}

    
    Element(const T& value, Element* prevElem) : data(value), next(nullptr), prev(prevElem) {}
};


template<typename T>
class ListIterator {
private:
    Element<T>* current;
    bool isForward; 

public:
    ListIterator(Element<T>* start = nullptr, bool forward = true)
        : current(start), isForward(forward) {
    }

    
    ListIterator& operator++() {
        if (current) {
            current = isForward ? current->next : current->prev;
        }
        return *this;
    }

    
    ListIterator& operator--() {
        if (current) {
            current = isForward ? current->prev : current->next;
        }
        return *this;
    }

   
    ListIterator operator++(int) {
        ListIterator temp = *this;
        ++(*this);
        return temp;
    }

    
    ListIterator operator--(int) {
        ListIterator temp = *this;
        --(*this);
        return temp;
    }

    
    T& operator*() const {
        if (!current) {
            throw std::runtime_error("Dereferencing null iterator");
        }
        return current->data;
    }

    T* operator->() const {
        if (!current) {
            throw std::runtime_error("Arrow operator on null iterator");
        }
        return &(current->data);
    }

    
    bool operator==(const ListIterator& other) const {
        return current == other.current;
    }

    bool operator!=(const ListIterator& other) const {
        return current != other.current;
    }

   
    Element<T>* getCurrent() const {
        return current;
    }
};


template<typename T>
class OneList {
private:
    Element<T>* head;
    Element<T>* tail;
    int listSize;

public:
    
    OneList() : head(nullptr), tail(nullptr), listSize(0) {}

   
    OneList(const OneList& other) : head(nullptr), tail(nullptr), listSize(0) {
        Element<T>* current = other.head;
        while (current) {
            push_back(current->data);
            current = current->next;
        }
    }

    
    ~OneList() {
        clear();
    }

    
    OneList& operator=(const OneList& other) {
        if (this != &other) {
            clear();
            Element<T>* current = other.head;
            while (current) {
                push_back(current->data);
                current = current->next;
            }
        }
        return *this;
    }

   
    void push_front(const T& value) {
        Element<T>* newElem = new Element<T>(value);
        if (empty()) {
            head = tail = newElem;
        }
        else {
            newElem->next = head;
            head = newElem;
        }
        listSize++;
    }

    
    void push_back(const T& value) {
        Element<T>* newElem = new Element<T>(value);
        if (empty()) {
            head = tail = newElem;
        }
        else {
            tail->next = newElem;
            tail = newElem;
        }
        listSize++;
    }

    
    void insert(int position, const T& value) {
        if (position < 0 || position > listSize) {
            throw std::out_of_range("Position out of range");
        }

        if (position == 0) {
            push_front(value);
        }
        else if (position == listSize) {
            push_back(value);
        }
        else {
            Element<T>* newElem = new Element<T>(value);
            Element<T>* current = head;

            for (int i = 0; i < position - 1; i++) {
                current = current->next;
            }

            newElem->next = current->next;
            current->next = newElem;
            listSize++;
        }
    }

    
    void pop_front() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }

        Element<T>* temp = head;
        head = head->next;

        if (!head) {
            tail = nullptr;
        }

        delete temp;
        listSize--;
    }

    
    void pop_back() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }

        if (head == tail) {
            delete head;
            head = tail = nullptr;
        }
        else {
            Element<T>* current = head;
            while (current->next != tail) {
                current = current->next;
            }

            delete tail;
            tail = current;
            tail->next = nullptr;
        }

        listSize--;
    }

    
    void remove(const T& value) {
        Element<T>* current = head;
        Element<T>* prev = nullptr;

        while (current) {
            if (current->data == value) {
                if (current == head) {
                    head = current->next;
                    if (!head) tail = nullptr;
                }
                else if (current == tail) {
                    tail = prev;
                    if (tail) tail->next = nullptr;
                }
                else {
                    prev->next = current->next;
                }

                Element<T>* toDelete = current;
                current = current->next;
                delete toDelete;
                listSize--;
            }
            else {
                prev = current;
                current = current->next;
            }
        }
    }

    
    int size() const {
        return listSize;
    }

    
    T& front() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return head->data;
    }

    const T& front() const {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return head->data;
    }

    
    T& back() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return tail->data;
    }

    const T& back() const {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return tail->data;
    }

    
    bool empty() const {
        return listSize == 0;
    }

   
    void clear() {
        while (!empty()) {
            pop_front();
        }
    }

    
    T& at(int index) {
        if (index < 0 || index >= listSize) {
            throw std::out_of_range("Index out of range");
        }

        Element<T>* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return current->data;
    }

    const T& at(int index) const {
        if (index < 0 || index >= listSize) {
            throw std::out_of_range("Index out of range");
        }

        Element<T>* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return current->data;
    }

    
    ListIterator<T> begin() {
        return ListIterator<T>(head, true);
    }

    
    ListIterator<T> end() {
        return ListIterator<T>(nullptr, true);
    }

    

    
    void bubbleSort(bool ascending = true) {
        if (listSize < 2) return;

        bool swapped;
        for (int i = 0; i < listSize - 1; i++) {
            swapped = false;
            Element<T>* current = head;
            Element<T>* prev = nullptr;

            for (int j = 0; j < listSize - i - 1; j++) {
                Element<T>* next = current->next;

                bool needSwap = ascending ?
                    (current->data > next->data) :
                    (current->data < next->data);

                if (needSwap) {
                    
                    std::swap(current->data, next->data);
                    swapped = true;
                }

                prev = current;
                current = current->next;
            }

           
            if (!swapped) break;
        }
    }

    
    void selectionSort(bool ascending = true) {
        if (listSize < 2) return;

        Element<T>* current = head;

        for (int i = 0; i < listSize - 1; i++) {
            Element<T>* minMax = current; 
            Element<T>* inner = current->next;

            
            while (inner) {
                if (ascending) {
                    if (inner->data < minMax->data) {
                        minMax = inner;
                    }
                }
                else {
                    if (inner->data > minMax->data) {
                        minMax = inner;
                    }
                }
                inner = inner->next;
            }

            
            if (minMax != current) {
                std::swap(current->data, minMax->data);
            }

            current = current->next;
        }
    }

    
    void bubbleSortNodeSwap(bool ascending = true) {
        if (listSize < 2) return;

        bool swapped;
        for (int i = 0; i < listSize - 1; i++) {
            swapped = false;
            Element<T>** h = &head;

            for (int j = 0; j < listSize - i - 1; j++) {
                Element<T>* p1 = *h;
                Element<T>* p2 = p1->next;

                bool needSwap = ascending ?
                    (p1->data > p2->data) :
                    (p1->data < p2->data);

                if (needSwap) {
                   
                    p1->next = p2->next;
                    p2->next = p1;
                    *h = p2;
                    swapped = true;

                    
                    if (p1->next == nullptr) {
                        tail = p1;
                    }
                }

                h = &((*h)->next);
            }

            if (!swapped) break;
        }
    }

   
    void print() const {
        Element<T>* current = head;
        std::cout << "[";
        while (current) {
            std::cout << current->data;
            if (current->next) std::cout << " -> ";
            current = current->next;
        }
        std::cout << "]" << std::endl;
    }

    
    void fillRandom(int count, int minVal = 1, int maxVal = 100) {
        clear();
        srand(time(nullptr));

        for (int i = 0; i < count; i++) {
            int val = minVal + rand() % (maxVal - minVal + 1);
            push_back(val);
        }
    }

   
    bool isSorted(bool ascending = true) const {
        if (listSize < 2) return true;

        Element<T>* current = head;
        while (current->next) {
            if (ascending) {
                if (current->data > current->next->data) {
                    return false;
                }
            }
            else {
                if (current->data < current->next->data) {
                    return false;
                }
            }
            current = current->next;
        }
        return true;
    }
};


template<typename T>
class DoubleList {
private:
    Element<T>* head;
    Element<T>* tail;
    int listSize;

public:
    DoubleList() : head(nullptr), tail(nullptr), listSize(0) {}

    DoubleList(const DoubleList& other) : head(nullptr), tail(nullptr), listSize(0) {
        Element<T>* current = other.head;
        while (current) {
            push_back(current->data);
            current = current->next;
        }
    }

    ~DoubleList() {
        clear();
    }

    DoubleList& operator=(const DoubleList& other) {
        if (this != &other) {
            clear();
            Element<T>* current = other.head;
            while (current) {
                push_back(current->data);
                current = current->next;
            }
        }
        return *this;
    }

    void push_front(const T& value) {
        Element<T>* newElem = new Element<T>(value);
        if (empty()) {
            head = tail = newElem;
        }
        else {
            newElem->next = head;
            head->prev = newElem;
            head = newElem;
        }
        listSize++;
    }

    void push_back(const T& value) {
        Element<T>* newElem = new Element<T>(value);
        if (empty()) {
            head = tail = newElem;
        }
        else {
            newElem->prev = tail;
            tail->next = newElem;
            tail = newElem;
        }
        listSize++;
    }

    void insert(int position, const T& value) {
        if (position < 0 || position > listSize) {
            throw std::out_of_range("Position out of range");
        }

        if (position == 0) {
            push_front(value);
        }
        else if (position == listSize) {
            push_back(value);
        }
        else {
            Element<T>* newElem = new Element<T>(value);
            Element<T>* current;

            if (position < listSize / 2) {
                current = head;
                for (int i = 0; i < position - 1; i++) {
                    current = current->next;
                }
            }
            else {
                current = tail;
                for (int i = listSize - 1; i > position; i--) {
                    current = current->prev;
                }
                current = current->prev;
            }

            newElem->next = current->next;
            newElem->prev = current;
            current->next->prev = newElem;
            current->next = newElem;

            listSize++;
        }
    }

    void pop_front() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }

        Element<T>* temp = head;
        head = head->next;

        if (head) {
            head->prev = nullptr;
        }
        else {
            tail = nullptr;
        }

        delete temp;
        listSize--;
    }

    void pop_back() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }

        Element<T>* temp = tail;
        tail = tail->prev;

        if (tail) {
            tail->next = nullptr;
        }
        else {
            head = nullptr;
        }

        delete temp;
        listSize--;
    }

    void remove(const T& value) {
        Element<T>* current = head;

        while (current) {
            if (current->data == value) {
                Element<T>* toDelete = current;

                if (current->prev) {
                    current->prev->next = current->next;
                }
                else {
                    head = current->next;
                }

                if (current->next) {
                    current->next->prev = current->prev;
                }
                else {
                    tail = current->prev;
                }

                current = current->next;
                delete toDelete;
                listSize--;
            }
            else {
                current = current->next;
            }
        }
    }

    int size() const {
        return listSize;
    }

    T& front() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return head->data;
    }

    const T& front() const {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return head->data;
    }

    T& back() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return tail->data;
    }

    const T& back() const {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return tail->data;
    }

    bool empty() const {
        return listSize == 0;
    }

    void clear() {
        while (!empty()) {
            pop_front();
        }
    }

    ListIterator<T> begin() {
        return ListIterator<T>(head, true);
    }

    ListIterator<T> end() {
        return ListIterator<T>(nullptr, true);
    }

    ListIterator<T> rbegin() {
        return ListIterator<T>(tail, false);
    }

    ListIterator<T> rend() {
        return ListIterator<T>(nullptr, false);
    }

    void print() const {
        Element<T>* current = head;
        std::cout << "[";
        while (current) {
            std::cout << current->data;
            if (current->next) std::cout << " <-> ";
            current = current->next;
        }
        std::cout << "]" << std::endl;
    }

    void printReverse() const {
        Element<T>* current = tail;
        std::cout << "[";
        while (current) {
            std::cout << current->data;
            if (current->prev) std::cout << " <-> ";
            current = current->prev;
        }
        std::cout << "]" << std::endl;
    }
};


bool isVowel(char c) {
    c = tolower(c);
    return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
        c == 'y' || c == 'а' || c == 'е' || c == 'и' || c == 'о' ||
        c == 'у' || c == 'ы' || c == 'э' || c == 'ю' || c == 'я');
}

void processOneListString(OneList<char>& list) {
    if (list.empty()) return;

    OneList<char> result;

    for (auto it = list.begin(); it != list.end(); ++it) {
        char c = *it;
        if (!isVowel(c)) {
            result.push_back(c);
        }
    }

    list = result;
}

void processDoubleListString(DoubleList<char>& list) {
    if (list.empty()) return;

    DoubleList<char> result;

    for (auto it = list.begin(); it != list.end(); ++it) {
        char c = *it;
        if (!isVowel(c)) {
            result.push_back(c);
        }
    }

    list = result;
}

template<typename ListType>
void inputStringToList(ListType& list) {
    std::cout << "Введите строку (для завершения введите точку '.'):\n";

    char ch;
    std::cin.get(ch);

    while (ch != '.' && ch != '\n') {
        list.push_back(ch);
        std::cin.get(ch);
    }
}


int main() {
    int choice;
    setlocale(LC_ALL, "RUS");
    do {
        std::cout << "\n==========================================";
        std::cout << "\nМеню программы (с сортировками):";
        std::cout << "\n1. Работа с односвязным списком + сортировки";
        std::cout << "\n2. Работа с двусвязным списком";
        std::cout << "\n3. Тестирование сортировок";
        std::cout << "\n4. Демонстрация всех операций со списком";
        std::cout << "\n0. Выход";
        std::cout << "\nВыберите действие: ";
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
        case 1: {
            OneList<char> stringList;

            std::cout << "\n=== Обработка строки в односвязном списке ===\n";
            inputStringToList(stringList);

            std::cout << "\nИсходная строка в списке: ";
            stringList.print();
            std::cout << "Размер списка: " << stringList.size() << std::endl;

            
            processOneListString(stringList);

            std::cout << "\nРезультат (без гласных): ";
            stringList.print();
            std::cout << "Размер после обработки: " << stringList.size() << std::endl;

           
            if (!stringList.empty()) {
                std::cout << "\n--- Сортировка символов ---\n";

                
                OneList<char> original = stringList;

                
                stringList.bubbleSort(true);
                std::cout << "После сортировки пузырьком (возрастание): ";
                stringList.print();

                stringList = original;
                stringList.selectionSort(false);
                std::cout << "После сортировки выбором (убывание): ";
                stringList.print();

                
                std::cout << "Список отсортирован по убыванию? "
                    << (stringList.isSorted(false) ? "Да" : "Нет") << std::endl;
            }
            break;
        }

        case 2: {
            DoubleList<char> stringList;

            std::cout << "\n=== Обработка строки в двусвязном списке ===\n";
            inputStringToList(stringList);

            std::cout << "\nИсходная строка в списке: ";
            stringList.print();

            processDoubleListString(stringList);

            std::cout << "\nРезультат (без гласных): ";
            stringList.print();
            break;
        }

        case 3: {
            std::cout << "\n=== Тестирование сортировок ===\n";

            OneList<int> numbers;
            int listSize;

            std::cout << "Введите размер списка для тестирования: ";
            std::cin >> listSize;

            
            numbers.fillRandom(listSize, 1, 100);

            std::cout << "\nИсходный список (" << listSize << " элементов):\n";
            numbers.print();

            
            OneList<int> bubbleList = numbers;
            std::cout << "\n1. Сортировка пузырьком (по возрастанию):\n";

            std::cout << "До сортировки: ";
            bubbleList.print();
            std::cout << "Отсортирован? " << (bubbleList.isSorted() ? "Да" : "Нет") << std::endl;

            bubbleList.bubbleSort(true);
            std::cout << "После сортировки: ";
            bubbleList.print();
            std::cout << "Отсортирован? " << (bubbleList.isSorted() ? "Да" : "Нет") << std::endl;

            
            OneList<int> selectionList = numbers;
            std::cout << "\n2. Сортировка выбором (по убыванию):\n";

            std::cout << "До сортировки: ";
            selectionList.print();
            std::cout << "Отсортирован по убыванию? "
                << (selectionList.isSorted(false) ? "Да" : "Нет") << std::endl;

            selectionList.selectionSort(false);
            std::cout << "После сортировки: ";
            selectionList.print();
            std::cout << "Отсортирован по убыванию? "
                << (selectionList.isSorted(false) ? "Да" : "Нет") << std::endl;

            
            std::cout << "\n3. Сравнение производительности:\n";

            
            OneList<int> bigList;
            bigList.fillRandom(50, 1, 1000);

            OneList<int> bigListCopy1 = bigList;
            OneList<int> bigListCopy2 = bigList;

            std::cout << "Список из 50 элементов для теста\n";

            
            std::cout << "Сортировка пузырьком... ";
            bigListCopy1.bubbleSort(true);
            std::cout << "выполнена. Отсортирован? "
                << (bigListCopy1.isSorted() ? "Да" : "Нет") << std::endl;

            
            std::cout << "Сортировка выбором... ";
            bigListCopy2.selectionSort(true);
            std::cout << "выполнена. Отсортирован? "
                << (bigListCopy2.isSorted() ? "Да" : "Нет") << std::endl;
            break;
        }

        case 4: {
            std::cout << "\n=== Демонстрация всех операций со списком ===\n";

            OneList<std::string> demoList;

            
            std::cout << "1. Добавление элементов:\n";
            demoList.push_front("первый");
            demoList.push_back("второй");
            demoList.push_back("третий");
            demoList.insert(1, "вставленный");
            demoList.push_back("повтор");
            demoList.push_back("повтор");
            demoList.print();

            
            std::cout << "\n2. Доступ к элементам:\n";
            std::cout << "Первый: " << demoList.front() << std::endl;
            std::cout << "Последний: " << demoList.back() << std::endl;
            std::cout << "Элемент на позиции 2: " << demoList.at(2) << std::endl;

            
            std::cout << "\n3. Удаление элементов:\n";
            demoList.remove("повтор");
            std::cout << "После удаления 'повтор': ";
            demoList.print();

            demoList.pop_front();
            std::cout << "После pop_front(): ";
            demoList.print();

            demoList.pop_back();
            std::cout << "После pop_back(): ";
            demoList.print();

            
            std::cout << "\n4. Сортировка строк:\n";

            OneList<std::string> sortDemo;
            sortDemo.push_back("яблоко");
            sortDemo.push_back("банан");
            sortDemo.push_back("апельсин");
            sortDemo.push_back("виноград");
            sortDemo.push_back("киви");

            std::cout << "Исходный список строк: ";
            sortDemo.print();

            sortDemo.bubbleSort(true);
            std::cout << "После сортировки пузырьком (А-Я): ";
            sortDemo.print();

            sortDemo.selectionSort(false);
            std::cout << "После сортировки выбором (Я-А): ";
            sortDemo.print();

            std::cout << "\nРазмер итогового списка: " << demoList.size() << std::endl;
            std::cout << "Список пуст? " << (demoList.empty() ? "Да" : "Нет") << std::endl;
            break;
        }

        case 0:
            std::cout << "Выход из программы." << std::endl;
            break;

        default:
            std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
        }

    } while (choice != 0);

    return 0;
}