/*#include <iostream>
#include <vector>
#include <random>
#include <clocale>
#include <utility>
#include <cassert>
#include <functional>

//Для итерации по столбцам матрицы
class ColumnIterator {
    std::vector<std::vector<int>>* data_{ nullptr };
    size_t columnIdx_{ static_cast<size_t>(-1) };
    size_t currentRow_{ static_cast<size_t>(-1) };
public:

    ColumnIterator() {}
    ColumnIterator(std::vector<std::vector<int>>& data, size_t columnIdx, size_t currentRow) :
        data_{ &data },
        columnIdx_{ columnIdx },
        currentRow_{ currentRow }
    {
    }
    ColumnIterator(ColumnIterator const& other) :
        data_(other.data_),
        columnIdx_(other.columnIdx_),
        currentRow_(other.currentRow_)
    {
    }
    ~ColumnIterator() {}

    ColumnIterator& operator=(ColumnIterator const& other) {
        data_ = other.data_;
        columnIdx_ = other.columnIdx_;
        currentRow_ = other.currentRow_;
        return *this;
    }

    int& operator*() {
        return (*data_)[currentRow_][columnIdx_];
    }

    const int& operator*() const {
        return (*data_)[currentRow_][columnIdx_];
    }

    bool operator==(ColumnIterator const& other)const {
        return data_ == other.data_ && columnIdx_ == other.columnIdx_ && currentRow_ == other.currentRow_;
    }

    bool operator!=(ColumnIterator const& other)const {
        return !operator==(other);
    }

    bool operator<(ColumnIterator const& right)const {
        return data_ == right.data_ && columnIdx_ == right.columnIdx_ && currentRow_ < right.currentRow_;
    }

    bool operator<=(ColumnIterator const& right)const {
        return data_ == right.data_ && columnIdx_ == right.columnIdx_ && currentRow_ <= right.currentRow_;
    }

    bool operator>(ColumnIterator const& right)const {
        return data_ == right.data_ && columnIdx_ == right.columnIdx_ && currentRow_ > right.currentRow_;
    }

    bool operator>=(ColumnIterator const& right)const {
        return data_ == right.data_ && columnIdx_ == right.columnIdx_ && currentRow_ >= right.currentRow_;
    }

    ColumnIterator& operator++() {
        ++currentRow_;
        return *this;
    }

    ColumnIterator operator++(int) {
        auto copy = *this;
        ++currentRow_;
        return copy;
    }

    ColumnIterator& operator--() {
        --currentRow_;
        return *this;
    }

    ColumnIterator operator--(int) {
        auto copy = *this;
        --currentRow_;
        return copy;
    }

    ColumnIterator operator+(int offset) const {
        ColumnIterator result = *this;
        result.currentRow_ += offset;
        return result;
    }

    ColumnIterator operator-(int offset) const {
        ColumnIterator result = *this;
        result.currentRow_ -= offset;
        return result;
    }

    std::ptrdiff_t operator-(ColumnIterator const& right)const {
        if (data_ != right.data_ || columnIdx_ != right.columnIdx_) {
            return 0;
        }
        return static_cast<std::ptrdiff_t>(currentRow_) - static_cast<std::ptrdiff_t>(right.currentRow_);
    }
};

class Matrix {
    std::vector<std::vector<int>> data_;
public:
    Matrix(size_t rowCount, size_t columnCount) :
        data_(rowCount, std::vector<int>(columnCount, 0))
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> distr(0, 1);

        for (auto& str : data_) {
            for (auto& elem : str) {
                elem = distr(gen);
            }
        }
    }

    Matrix(Matrix const& other) :data_(other.data_) {}
    ~Matrix() {}

    Matrix& operator=(Matrix const& other) {
        data_ = other.data_;
        return *this;
    }

    size_t RowCount()const {
        return data_.size();
    }

    size_t ColumnCount()const {
        if (RowCount() == 0) {
            return 0;
        }
        else {
            return data_[0].size();
        }
    }

    friend std::ostream& operator<<(std::ostream& ostream, Matrix const& matrix) {
        for (auto& str : matrix.data_) {
            for (auto& elem : str) {
                ostream << elem << "\t";
            }
            ostream << std::endl;
        }
        return ostream;
    }

    auto getRangeForRow(size_t rowIdx) {
        assert(rowIdx < data_.size());
        return std::pair{ data_[rowIdx].begin(), data_[rowIdx].end() };
    }

    auto getRangeForColumn(size_t colIdx) {
        assert(colIdx < ColumnCount());
        return std::pair{ ColumnIterator(data_, colIdx, 0), ColumnIterator(data_, colIdx, data_.size()) };
    }
};

//Счётчик операций
class OperationCounter {
    size_t comparisons_{ 0 };
    size_t permutations_{ 0 };
public:
    OperationCounter() {}
    ~OperationCounter() {}

    void AddComparison() {
        ++comparisons_;
    }

    void AddPermutation() {
        ++permutations_;
    }

    size_t ComparisonCount()const {
        return comparisons_;
    }

    size_t PermutationCount()const {
        return permutations_;
    }

    void Reset() {
        comparisons_ = 0;
        permutations_ = 0;
    }
};

//Алгоритм сортировки пузырьком
class BubbleSort {
public:
    BubbleSort() {}
    ~BubbleSort() {}

    template<typename Iterator, typename Cmp>
    void operator()(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter)const {
        if (first == last) return;

        for (Iterator i = first; i != last; ++i) {
            for (Iterator j = first; j != last - 1; ++j) {
                Iterator next = j + 1;
                counter.AddComparison();
                if (cmp(*next, *j)) {
                    counter.AddPermutation();
                    std::swap(*j, *next);
                }
            }
        }
    }
};

//Алгоритм сортировки отбором
class SelectionSort {
public:
    SelectionSort() {}
    ~SelectionSort() {}

    template<typename Iterator, typename Cmp>
    void operator()(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter)const {
        if (first == last) return;

        for (Iterator i = first; i != last - 1; ++i) {
            Iterator min = i;
            for (Iterator j = i + 1; j != last; ++j) {
                counter.AddComparison();
                if (cmp(*j, *min)) {
                    min = j;
                }
            }
            if (min != i) {
                counter.AddPermutation();
                std::swap(*i, *min);
            }
        }
    }
};

//Алгоритм сортировки вставкой
class InsertionSort {
public:
    InsertionSort() {}
    ~InsertionSort() {}

    template<typename Iterator, typename Cmp>
    void operator()(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter)const {
        if (first == last) return;

        for (Iterator i = first + 1; i != last; ++i) {
            auto key = *i;
            Iterator j = i;

            while (j != first) {
                Iterator prev = j - 1;
                counter.AddComparison();
                if (cmp(key, *prev)) {
                    counter.AddPermutation();
                    *j = *prev;
                    j = prev;
                }
                else {
                    break;
                }
            }
            *j = key;
        }
    }
};

//Алгоритм сортировки Шелла
class ShellSort {
public:
    ShellSort() {}
    ~ShellSort() {}

    template<typename Iterator, typename Cmp>
    void operator()(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter)const {
        if (first == last) return;

        auto n = last - first;
        for (auto gap = n / 2; gap > 0; gap /= 2) {
            for (Iterator i = first + gap; i != last; ++i) {
                auto temp = *i;
                Iterator j = i;

                while (j >= first + gap) {
                    Iterator prev = j - gap;
                    counter.AddComparison();
                    if (cmp(temp, *prev)) {
                        counter.AddPermutation();
                        *j = *prev;
                        j = prev;
                    }
                    else {
                        break;
                    }
                }
                *j = temp;
            }
        }
    }
};

//Алгоритм быстрой сортировки (упрощенная версия без проблемных операторов)
class QuickSort {
    template <typename Iterator, typename Cmp>
    static Iterator partition(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter) {
        auto pivot = *(last - 1);
        Iterator i = first;

        for (Iterator j = first; j != last - 1; ++j) {
            counter.AddComparison();
            if (cmp(*j, pivot)) {
                if (i != j) {
                    counter.AddPermutation();
                    std::swap(*i, *j);
                }
                ++i;
            }
        }

        if (i != last - 1) {
            counter.AddPermutation();
            std::swap(*i, *(last - 1));
        }
        return i;
    }

    template <typename Iterator, typename Cmp>
    static void quick_sort(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter) {
        if (last - first > 1) {
            Iterator pivot = partition(first, last, cmp, counter);
            quick_sort(first, pivot, cmp, counter);
            quick_sort(pivot + 1, last, cmp, counter);
        }
    }

public:
    QuickSort() {}
    ~QuickSort() {}

    template<typename Iterator, typename Cmp>
    void operator()(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter)const {
        if (first == last) return;
        quick_sort(first, last, cmp, counter);
    }
};

//Алгоритм сортировки матрицы
template<typename SortMethod>
void fullSort(Matrix& matrix, OperationCounter& counter) {
    SortMethod sortMethod{};

    if (matrix.RowCount() <= 1) return;

    // Первая строка по возрастанию
    if (matrix.RowCount() >= 1) {
        auto [beg, end] = matrix.getRangeForRow(0);
        sortMethod(beg, end, std::less<int>{}, counter);
    }

    // Последняя строка по убыванию
    if (matrix.RowCount() >= 2) {
        auto [beg, end] = matrix.getRangeForRow(matrix.RowCount() - 1);
        sortMethod(beg, end, std::greater<int>{}, counter);
    }

    // Столбцы
    if (matrix.RowCount() >= 4 && matrix.ColumnCount() >= 1) {
        for (size_t colIdx = 0; colIdx < matrix.ColumnCount(); ++colIdx) {
            auto [colBeg, colEnd] = matrix.getRangeForColumn(colIdx);

            // Пропускаем первую и последнюю строки
            ColumnIterator start = colBeg + 1;
            ColumnIterator finish = colEnd - 1;

            if (finish - start > 1) {
                if (colIdx % 2 == 0) {
                    sortMethod(start, finish, std::greater<int>{}, counter);
                }
                else {
                    sortMethod(start, finish, std::less<int>{}, counter);
                }
            }
        }
    }
}

int main() {
    setlocale(LC_ALL, "");

    std::cout << "Введите размер матрицы: M = ";
    size_t m;
    std::cin >> m;

    const Matrix matrix{ m * 2, m };

    std::cout << "Исходная матрица:\n";
    std::cout << matrix << "\n";

    OperationCounter counters[5];

    auto matrix1{ matrix };
    fullSort<BubbleSort>(matrix1, counters[0]);
    std::cout << "Результат сортировки пузырьком:\n" << matrix1 << "\n";

    auto matrix2{ matrix };
    fullSort<SelectionSort>(matrix2, counters[1]);
    std::cout << "Результат сортировки отбором:\n" << matrix2 << "\n";

    auto matrix3{ matrix };
    fullSort<InsertionSort>(matrix3, counters[2]);
    std::cout << "Результат сортировки вставкой:\n" << matrix3 << "\n";

    auto matrix4{ matrix };
    fullSort<ShellSort>(matrix4, counters[3]);
    std::cout << "Результат сортировки Шелла:\n" << matrix4 << "\n";

    auto matrix5{ matrix };
    fullSort<QuickSort>(matrix5, counters[4]);
    std::cout << "Результат быстрой сортировки:\n" << matrix5 << "\n";

    std::cout << "Результаты подсчётов числа операций:\n";
    std::cout << "Метод\t\tСравнения\tПерестановки\n";
    std::cout << "Пузырьком\t" << counters[0].ComparisonCount() << "\t\t" << counters[0].PermutationCount() << "\n";
    std::cout << "Отбором\t\t" << counters[1].ComparisonCount() << "\t\t" << counters[1].PermutationCount() << "\n";
    std::cout << "Вставкой\t" << counters[2].ComparisonCount() << "\t\t" << counters[2].PermutationCount() << "\n";
    std::cout << "Шелла\t\t" << counters[3].ComparisonCount() << "\t\t" << counters[3].PermutationCount() << "\n";
    std::cout << "Быстрая\t\t" << counters[4].ComparisonCount() << "\t\t" << counters[4].PermutationCount() << "\n";

    return 0;
}*/
#include <iostream>
#include <vector>
#include <random>
#include <clocale>
#include <utility>
#include <cassert>
#include <functional>
#include <memory>

//Для итерации по столбцам матрицы
class ColumnIterator {
    std::vector<std::vector<int>>* data_{ nullptr };
    size_t columnIdx_{ static_cast<size_t>(-1) };
    size_t currentRow_{ static_cast<size_t>(-1) };
public:

    ColumnIterator() {}
    ColumnIterator(std::vector<std::vector<int>>& data, size_t columnIdx, size_t currentRow) :
        data_{ &data },
        columnIdx_{ columnIdx },
        currentRow_{ currentRow }
    {
    }
    ColumnIterator(ColumnIterator const& other) :
        data_(other.data_),
        columnIdx_(other.columnIdx_),
        currentRow_(other.currentRow_)
    {
    }
    ~ColumnIterator() {}

    ColumnIterator& operator=(ColumnIterator const& other) {
        data_ = other.data_;
        columnIdx_ = other.columnIdx_;
        currentRow_ = other.currentRow_;
        return *this;
    }

    int& operator*() {
        return (*data_)[currentRow_][columnIdx_];
    }

    const int& operator*() const {
        return (*data_)[currentRow_][columnIdx_];
    }

    bool operator==(ColumnIterator const& other)const {
        return data_ == other.data_ && columnIdx_ == other.columnIdx_ && currentRow_ == other.currentRow_;
    }

    bool operator!=(ColumnIterator const& other)const {
        return !operator==(other);
    }

    bool operator<(ColumnIterator const& right)const {
        return data_ == right.data_ && columnIdx_ == right.columnIdx_ && currentRow_ < right.currentRow_;
    }

    bool operator<=(ColumnIterator const& right)const {
        return data_ == right.data_ && columnIdx_ == right.columnIdx_ && currentRow_ <= right.currentRow_;
    }

    bool operator>(ColumnIterator const& right)const {
        return data_ == right.data_ && columnIdx_ == right.columnIdx_ && currentRow_ > right.currentRow_;
    }

    bool operator>=(ColumnIterator const& right)const {
        return data_ == right.data_ && columnIdx_ == right.columnIdx_ && currentRow_ >= right.currentRow_;
    }

    ColumnIterator& operator++() {
        ++currentRow_;
        return *this;
    }

    ColumnIterator operator++(int) {
        auto copy = *this;
        ++currentRow_;
        return copy;
    }

    ColumnIterator& operator--() {
        --currentRow_;
        return *this;
    }

    ColumnIterator operator--(int) {
        auto copy = *this;
        --currentRow_;
        return copy;
    }

    ColumnIterator operator+(int offset) const {
        ColumnIterator result = *this;
        result.currentRow_ += offset;
        return result;
    }

    ColumnIterator operator-(int offset) const {
        ColumnIterator result = *this;
        result.currentRow_ -= offset;
        return result;
    }

    std::ptrdiff_t operator-(ColumnIterator const& right)const {
        if (data_ != right.data_ || columnIdx_ != right.columnIdx_) {
            return 0;
        }
        return static_cast<std::ptrdiff_t>(currentRow_) - static_cast<std::ptrdiff_t>(right.currentRow_);
    }
};

class Matrix {
    std::vector<std::vector<int>> data_;
public:
    Matrix(size_t rowCount, size_t columnCount) :
        data_(rowCount, std::vector<int>(columnCount, 0))
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> distr(0, 9);

        for (auto& str : data_) {
            for (auto& elem : str) {
                elem = distr(gen);
            }
        }
    }

    Matrix(Matrix const& other) :data_(other.data_) {}
    ~Matrix() {}

    Matrix& operator=(Matrix const& other) {
        data_ = other.data_;
        return *this;
    }

    size_t RowCount()const {
        return data_.size();
    }

    size_t ColumnCount()const {
        if (RowCount() == 0) {
            return 0;
        }
        else {
            return data_[0].size();
        }
    }

    friend std::ostream& operator<<(std::ostream& ostream, Matrix const& matrix) {
        for (auto& str : matrix.data_) {
            for (auto& elem : str) {
                ostream << elem << "\t";
            }
            ostream << std::endl;
        }
        return ostream;
    }

    auto getRangeForRow(size_t rowIdx) {
        assert(rowIdx < data_.size());
        return std::pair{ data_[rowIdx].begin(), data_[rowIdx].end() };
    }

    auto getRangeForColumn(size_t colIdx) {
        assert(colIdx < ColumnCount());
        return std::pair{ ColumnIterator(data_, colIdx, 0), ColumnIterator(data_, colIdx, data_.size()) };
    }
};

//Счётчик операций
class OperationCounter {
    size_t comparisons_{ 0 };
    size_t permutations_{ 0 };
public:
    OperationCounter() {}
    ~OperationCounter() {}

    void AddComparison() {
        ++comparisons_;
    }

    void AddPermutation() {
        ++permutations_;
    }

    size_t ComparisonCount()const {
        return comparisons_;
    }

    size_t PermutationCount()const {
        return permutations_;
    }

    void Reset() {
        comparisons_ = 0;
        permutations_ = 0;
    }
};

//Алгоритм сортировки пузырьком
class BubbleSort {
public:
    BubbleSort() {}
    ~BubbleSort() {}

    template<typename Iterator, typename Cmp>
    void operator()(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter) const {
        if (first == last) return;

        auto n = last - first;
        // Внешний цикл: n-1 проходов достаточно
        for (decltype(n) i = 0; i < n - 1; ++i) {
            bool swapped = false;
            // Внутренний цикл: до last - 1 - i (последние i элементов уже на месте)
            for (Iterator j = first; j != last - 1 - i; ++j) {
                Iterator next = j + 1;
                counter.AddComparison();
                if (cmp(*next, *j)) {
                    counter.AddPermutation();
                    std::swap(*j, *next);
                    swapped = true;
                }
            }
            // Оптимизация: если не было обменов — массив отсортирован
            if (!swapped) break;
        }
    }
};

//Алгоритм сортировки отбором
class SelectionSort {
public:
    SelectionSort() {}
    ~SelectionSort() {}

    template<typename Iterator, typename Cmp>
    void operator()(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter)const {
        if (first == last) return;

        for (Iterator i = first; i != last - 1; ++i) {
            Iterator min = i;
            for (Iterator j = i + 1; j != last; ++j) {
                counter.AddComparison();
                if (cmp(*j, *min)) {
                    min = j;
                }
            }
            if (min != i) {
                counter.AddPermutation();
                std::swap(*i, *min);
            }
        }
    }
};

//Алгоритм сортировки вставкой
class InsertionSort {
public:
    InsertionSort() {}
    ~InsertionSort() {}

    template<typename Iterator, typename Cmp>
    void operator()(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter)const {
        if (first == last) return;

        for (Iterator i = first + 1; i != last; ++i) {
            auto key = *i;
            Iterator j = i;

            while (j != first) {
                Iterator prev = j - 1;
                counter.AddComparison();
                if (cmp(key, *prev)) {
                    counter.AddPermutation();
                    *j = *prev;
                    j = prev;
                }
                else {
                    break;
                }
            }
            *j = key;
        }
    }
};

//Алгоритм сортировки Шелла
class ShellSort {
public:
    ShellSort() {}
    ~ShellSort() {}

    template<typename Iterator, typename Cmp>
    void operator()(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter)const {
        if (first == last) return;

        auto n = last - first;
        for (auto gap = n / 2; gap > 0; gap /= 2) {
            for (Iterator i = first + gap; i != last; ++i) {
                auto temp = *i;
                Iterator j = i;

                while (j >= first + gap) {
                    Iterator prev = j - gap;
                    counter.AddComparison();
                    if (cmp(temp, *prev)) {
                        counter.AddPermutation();
                        *j = *prev;
                        j = prev;
                    }
                    else {
                        break;
                    }
                }
                *j = temp;
            }
        }
    }
};

//Алгоритм быстрой сортировки (ИСПРАВЛЕННАЯ версия)
class QuickSort {
    template <typename Iterator, typename Cmp>
    static Iterator partition(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter) {
        auto pivot = *(last - 1);
        Iterator i = first;

        for (Iterator j = first; j != last - 1; ++j) {
            counter.AddComparison();
            if (cmp(*j, pivot)) {
                // ИСПРАВЛЕНИЕ: считаем перестановку только если i != j
                if (i != j) {
                    counter.AddPermutation();
                    std::swap(*i, *j);
                }
                ++i;
            }
        }

        // ИСПРАВЛЕНИЕ: считаем перестановку только если i != last-1
        if (i != last - 1) {
            counter.AddPermutation();
            std::swap(*i, *(last - 1));
        }
        return i;
    }

    template <typename Iterator, typename Cmp>
    static void quick_sort(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter) {
        if (last - first > 1) {
            Iterator pivot = partition(first, last, cmp, counter);
            quick_sort(first, pivot, cmp, counter);
            quick_sort(pivot + 1, last, cmp, counter);
        }
    }

public:
    QuickSort() {}
    ~QuickSort() {}

    template<typename Iterator, typename Cmp>
    void operator()(Iterator first, Iterator last, Cmp cmp, OperationCounter& counter)const {
        if (first == last) return;
        quick_sort(first, last, cmp, counter);
    }
};

//Алгоритм сортировки матрицы
template<typename SortMethod>
void fullSort(Matrix& matrix, OperationCounter& counter) {
    SortMethod sortMethod{};

    if (matrix.RowCount() <= 1) return;

    // Первая строка по возрастанию
    if (matrix.RowCount() >= 1) {
        auto [beg, end] = matrix.getRangeForRow(0);
        sortMethod(beg, end, std::less<int>{}, counter);
    }

    // Последняя строка по убыванию
    if (matrix.RowCount() >= 2) {
        auto [beg, end] = matrix.getRangeForRow(matrix.RowCount() - 1);
        sortMethod(beg, end, std::greater<int>{}, counter);
    }

    // Столбцы
    if (matrix.RowCount() >= 4 && matrix.ColumnCount() >= 1) {
        for (size_t colIdx = 0; colIdx < matrix.ColumnCount(); ++colIdx) {
            auto [colBeg, colEnd] = matrix.getRangeForColumn(colIdx);

            // Пропускаем первую и последнюю строки
            ColumnIterator start = colBeg + 1;
            ColumnIterator finish = colEnd - 1;

            if (finish - start > 1) {
                if (colIdx % 2 == 0) {
                    sortMethod(start, finish, std::greater<int>{}, counter);
                }
                else {
                    sortMethod(start, finish, std::less<int>{}, counter);
                }
            }
        }
    }
}

int main() {
    setlocale(LC_ALL, "");

    std::cout << "Введите размер матрицы: M = ";
    size_t m;
    std::cin >> m;

    // Создаем оригинальную матрицу
    const Matrix original_matrix{ m * 2, m };

    std::cout << "Исходная матрица:\n";
    std::cout << original_matrix << "\n";

    OperationCounter counters[5];

    // Сортируем последовательно, переиспользуя память
    Matrix matrix1 = original_matrix;
    fullSort<BubbleSort>(matrix1, counters[0]);
    std::cout << "Результат сортировки пузырьком:\n" << matrix1 << "\n";

    Matrix matrix2 = original_matrix;
    fullSort<SelectionSort>(matrix2, counters[1]);
    std::cout << "Результат сортировки отбором:\n" << matrix2 << "\n";

    Matrix matrix3 = original_matrix;
    fullSort<InsertionSort>(matrix3, counters[2]);
    std::cout << "Результат сортировки вставкой:\n" << matrix3 << "\n";

    Matrix matrix4 = original_matrix;
    fullSort<ShellSort>(matrix4, counters[3]);
    std::cout << "Результат сортировки Шелла:\n" << matrix4 << "\n";

    Matrix matrix5 = original_matrix;
    fullSort<QuickSort>(matrix5, counters[4]);
    std::cout << "Результат быстрой сортировки:\n" << matrix5 << "\n";

    std::cout << "Результаты подсчётов числа операций:\n";
    std::cout << "Метод\t\tСравнения\tПерестановки\n";
    std::cout << "Пузырьком\t" << counters[0].ComparisonCount() << "\t\t" << counters[0].PermutationCount() << "\n";
    std::cout << "Отбором\t\t" << counters[1].ComparisonCount() << "\t\t" << counters[1].PermutationCount() << "\n";
    std::cout << "Вставкой\t" << counters[2].ComparisonCount() << "\t\t" << counters[2].PermutationCount() << "\n";
    std::cout << "Шелла\t\t" << counters[3].ComparisonCount() << "\t\t" << counters[3].PermutationCount() << "\n";
    std::cout << "Быстрая\t\t" << counters[4].ComparisonCount() << "\t\t" << counters[4].PermutationCount() << "\n";

    return 0;
}