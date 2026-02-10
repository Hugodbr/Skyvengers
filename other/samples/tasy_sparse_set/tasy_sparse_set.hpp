#ifndef TASY_SPARSE_SET
#define TASY_SPARSE_SET

#include <cstdlib>
//#include <memory>
#include <utility>
#include <iterator>
#include <vector>
#include "../tasy_any_vector/tasy_any_vector.hpp"

namespace tasy{
struct sparse_set{
    using index_t = uint32_t;
    using key_t = uint32_t;
protected:
    any_vector data;
    /**
     * INDEX ARRAY
     * Array que pasa de posición en el array disperso a posiición en el array denso
     */
    std::vector<index_t> indices;
    /**
     * BACKLINK ARRAY
     * Array que pasa de posición en el array denso a ID/posición en el array disperso
     */
    std::vector<key_t> keys;
    index_t n_elems=0;
public:

    ~sparse_set();
    template <typename T>
    void destroy();

    sparse_set() = default;
    template <typename T>
    explicit sparse_set(const std::size_t initialSize, const T& defaultValue);
    template <typename T>
    sparse_set(std::initializer_list<T> initList);
    //By Ref
    sparse_set(const sparse_set &other) = delete;
    sparse_set &operator=(const sparse_set &other) = delete;
    //By move
    //sparse_set &operator=(sparse_set &&other);
    //sparse_set(sparse_set &&other) noexcept;

    //ITERATORS---------------------------------------------------------------
    template <class T>
    struct View{
        sparse_set* s;
        struct iterator{
            T* p;
            T& operator*() const{return *p;}
            iterator& operator++(){++p; return *this; }
            friend bool operator != (const iterator& a, const iterator& b){
                return a.p != b.p;
            }
        };
        iterator begin() { 
            return iterator{
                (s->data.as<T>()).begin_pt()
            }; 
        }
        iterator end() {
            return iterator{ 
                (s->data.as<T>()).end_pt()
            }; 
        }
    };
    template<class T>
    View<T> as(){ 
        return View<T>{this};
    }
    /*Para ITERAR SOBRE UN SPARSE SET set se hace así:
        sparse_set s;
        for(auto& cmp : s.as<transformComponent>())
        {
        }
    */
    //CAPACITY---------------------------------------------------------------
    /**
     * Returns true if the number of elements in this container equals zero
     */
    bool empty(){return n_elems==0;}
    /**
     * Returns number of existing elements in this container
     */
    size_t size(){return n_elems; }
    /**
     * Returns total number of elements that this container could hold
     */
    size_t max_size(){return size_t{0};}

    //MODIFIERS---------------------------------------------------
    /**
     * Erase all elements from the container
     * After this call, size() returns zero.
     **/
    void clear();
    /**
     * Insert element if its not already contained
     * Returns true only if the element was inserted 
    **/
    template<class T>
    bool insert(const int idx, T&& value);
    /**
     * If there was already an element at position idx assigns value to that element
     * Otherwise inserts the element as ig by insert
     * Returns true if the insert took place, and false if the assignment took place
     */
    template<class T>
    bool insert_or_assign(const int idx, T&& value);

    /**
     * Inserts a new element into the container constructed in place with the given args, if there is no element with the key in the container.
     * The constructor of the element is called with the arguments given in args
     * Returns true if the element was inserted, false otherwise
     */
    template<class T, class... Args>
    bool emplace(const int idx, Args&&... args);

    /**
     * If there is already an element with the given index it does nothing, otherwise insert element in idx
     * returns true if the element was inserted, false otherwise
     */
    template <class T>
    bool tryEmplace(const int idx, T&& element);

    /**
     * Remove element with index idx from container. This does not call its destructor.
     * Returns true if the element was erased, false if there was not an element to erase with that idx
     */
    template <class T>
    bool erase(const int idx);

    /**
     * Exchanges the contents of the container with those of other. Does not invoke any move, copy, or swap operations on individual elements.
     */
    template <class T>
    void swap(sparse_set& other);

    /**
     * Eliminates from the container element in position idx and returns it
     */
    template <class T>
    T extract(const int idx);

    // Does it make sense to merge two sparseSets?
    //void merge(sparse_set& other);

    /** 
     * Returns a reference to the value of the element with specified idx. 
     * If no such element exists, an exception of type std::out_of_range is thrown.
    */
    template <class T>
    T& at(const int idx);
    /** 
     * Returns a reference to the value of the element with specified idx. 
     * If no such element exists, an exception of type std::out_of_range is thrown.
    */
    template <class T>
    const T& at(const int idx) const;

    /**
     * Returns a reference to the value stored in index idx, performing an insertion if such key does not already exist
     */
    template <typename T>
    T& operator[](const int idx);

    /**
     * Returns the number of elements with key that compares equal to the specified argument key, which is either ​0​ or 1 since this container does not allow duplicates.
     */
    template <typename T>
    int count(const int idx);
};

//METHOD DECLARATION-----------------------------------------------------------------
template <typename T>
void destroy(){

}
template <typename T>
sparse_set::sparse_set(const std::size_t initialSize, const T& defaultValue){

}
template <typename T>
sparse_set::sparse_set(std::initializer_list<T> initList){

}

template<class T>
bool sparse_set::insert(const int idx, T&& value){

}
template<class T>
bool sparse_set::insert_or_assign(const int idx, T&& value){

}
template<class T, class... Args>
bool sparse_set::emplace(const int idx, Args&&... args){

}
template <class T>
bool sparse_set::tryEmplace(const int idx, T&& element){

}
template <class T>
bool sparse_set::erase(const int idx){

}
template <class T>
void sparse_set::swap(sparse_set& other){

}
template <class T>
T sparse_set::extract(const int idx){

}
template <class T>
T& sparse_set::at(const int idx){

}
template <class T>
const T& sparse_set::at(const int idx) const{

}
template <typename T>
T& sparse_set::operator[](const int idx){

}
template <typename T>
int sparse_set::count(const int idx){
    
}
}
#endif