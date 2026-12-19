#include <vector>
#include <list>
#include <functional>
#include <cassert>
#include <iostream>


template <
    typename T, 
    typename Hash = std::hash<T> // Хеш-функция по умолчанию
>
class HashSet {
private:
    // Тип для хранения элементов (ключей) в цепочке
    using Element = T;
    
    // Тип для цепочки (связанный список элементов)
    using Bucket = std::list<Element>;
    
    // Вектор корзин
    std::vector<Bucket> table;
    
    Hash hasher;
    size_t num_buckets;

    // Вспомогательный метод для получения индекса корзины
    size_t getBucketIndex(const T& element) const;

public:
    // Конструктор
    explicit HashSet(size_t initial_buckets = 101);
    
    // Основные операции
    void insert(const T& element); // Добавить элемент
    bool contains(const T& element) const; // Проверить наличие
    void remove(const T& element); // Удалить элемент
};
//t1
template <
    typename T, 
    typename Hash
>
size_t HashSet<T, Hash>::getBucketIndex(const T& element) const{
    return hasher(element) % num_buckets;
}


template <
    typename T, 
    typename Hash
>
HashSet<T, Hash>::HashSet(size_t initial_buckets){
    table.resize(initial_buckets);
    num_buckets=initial_buckets;
}
 
//t2
template <
    typename T, 
    typename Hash
>
bool HashSet<T, Hash>::contains(const T& element) const{
    for(const auto &x: table[getBucketIndex(element)]){
        if(x==element){
            return true;
        }
    }
    return false;
}

//t3

template <
    typename T, 
    typename Hash
>
void HashSet<T, Hash>::insert(const T& element){
    if(contains(element)) return;
    table[getBucketIndex(element)].push_back(element);
}

//t4
template <
    typename T, 
    typename Hash
>
void HashSet<T, Hash>::remove(const T& element){
      table[getBucketIndex(element)].remove(element);
}


//t1
void testT1() {
    HashSet<int> set;

    set.insert(10);

    assert(set.contains(10));
    assert(!set.contains(20));
}

//t2
void testT2() {
    HashSet<int> set;

    set.insert(1);
    set.insert(2);
    set.insert(3);

    assert(set.contains(1));
    assert(set.contains(2));
    assert(set.contains(3));
    assert(!set.contains(4));
}

//t3
void testT3() {
    HashSet<int> set;

    set.insert(5);
    set.insert(10);
    set.insert(15);

    assert(set.contains(5));
    assert(set.contains(10));
    assert(set.contains(15));

    set.insert(5);

    assert(set.contains(5));
}

//t4
void testT4() {
    HashSet<int> set;

    set.insert(1);
    set.insert(2);
    set.insert(3);

    set.remove(2);

    assert(!set.contains(2));
    assert(set.contains(1));
    assert(set.contains(3));

    set.remove(1);
    set.remove(3);

    assert(!set.contains(1));
    assert(!set.contains(3));
}

int main() {
    testT1();
    testT2();
    testT3();
    testT4();

    std::cout << "all tests!!\n";

    return 0;
}
