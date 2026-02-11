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
    using index_t = size_t;
    using key_t = size_t;
protected:
    const key_t UNUSED = key_t(-1);
    any_vector data{};
    /**
     * INDEX ARRAY
     * Array que pasa de posición en el array disperso a posiición en el array denso
     * Its values are set to unused if void
     */
    std::vector<index_t> indices{};
    /**
     * BACKLINK ARRAY
     * Array que pasa de posición en el array denso a ID/posición en el array disperso
     * Its values can contain trash memory. The last element with valid data is (n_elems-1)
     */
    std::vector<key_t> keys{};
    key_t n_elems=0;
    key_t reserved_elems=0; 
    /**
     * Extend the capacity of this structure to hold totalCapacity elements
     * Asserts that newTotalCapacity is greater than reserved_elems
     */
    template <typename T>
    void extendToFit(key_t totalCapacity);
public:
    /**
     * gives you a constant reference to the BACKLINK array
     */
    const std::vector<key_t>& get_dense_to_index_vector() const{
        return keys;
    };
    /**
     * gives you a constant reference to the INDEX array
     */
    const std::vector<index_t>& get_index_to_dense_vector() const{
        return indices;
    };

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
                (s->data.iter<T>()).begin()
            }; 
        }
        iterator end() {
            return iterator{ 
                (s->data.iter<T>()).end()
            }; 
        }
    };
    template<class T>
    View<T> iter(){ 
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
     * Insert element if its not already contained, otherwise does nothing
     * Returns true only if the element was inserted 
    **/
    template<class T>
    bool insert(const sparse_set::key_t idx, T&& value);
    /**
     * If there was already an element at position idx assigns value to that element
     * Otherwise inserts the element as if by insert
     * Returns true if the insert took place, and false if the assignment took place
     */
    template<class T>
    bool insert_or_assign(const sparse_set::key_t idx, T&& value);

    /**
     * Inserts a new element into the container constructed in place with the given args only if there is no element with the key in the container. Otherwise does nothing
     * The constructor of the element is called with the arguments given in args
     * Returns true if the element was inserted, false otherwise
     */
    template<class T, class... Args>
    bool emplace(const sparse_set::key_t idx, Args&&... args);

    /**
     * Remove element with index idx from container. This does not call its destructor.
     * Returns true if the element was erased, false if there was not an element to erase with that idx
     */
    template <class T>
    bool erase(const sparse_set::key_t idx);

    /**
     * Exchanges the contents of the container with those of other. Does not invoke any move, copy, or swap operations on individual elements.
     */
    /*
    template <class T>
    void swap(sparse_set& other);
    */
    /**
     * Eliminates from the container element in position idx and returns it
     */
    template <class T>
    T extract(const sparse_set::key_t idx);

    // Does it make sense to merge two sparseSets?
    //void merge(sparse_set& other);

    /** 
     * Returns a reference to the value of the element with specified idx. 
     * If no such element exists, an exception of type std::out_of_range is thrown.
    */
    template <class T>
    T& at(const sparse_set::key_t idx);
    /** 
     * Returns a reference to the value of the element with specified idx. 
     * If no such element exists, an exception of type std::out_of_range is thrown.
    */
    template <class T>
    const T& at(const sparse_set::key_t idx) const;

    /**
     * Returns a reference to the value stored in index idx, performing an insertion if such key does not already exist
     */
    template <typename T>
    T& operator[](const sparse_set::key_t idx);

    /**
     * Returns the number of elements with key that compares equal to the specified argument key, which is either ​0​ or 1 since this container does not allow duplicates.
     */
    template <typename T>
    int count(const sparse_set::key_t idx);

    /**
     * Finds an element with index equal to idx and returns its iterator
     * If the element in that idx does not exist or the index is greater than the number of elements this function returns sparse_set.end()
     */
    template <typename T>
    typename sparse_set::View<T>::iterator find(const key_t idx);

    /**
     * Returns true if an element with the given idx exists in the container
     */
    template <typename T>
    bool contains(const key_t idx);
};

//METHOD DECLARATION-----------------------------------------------------------------
template <typename T>
void destroy(){
    data.destroy<T>();
    indices.destroy();
    keys.destroy();
}


template<class T>
bool sparse_set::insert(const sparse_set::key_t idx, T&& value){
    if(idx >= reserved_elems){
        extendToFit(idx+1);
    }
    else if(indices[idx]!=UNUSED){
        return false;
    }
    indices[idx] = n_elems;
    keys.push_back(idx);
    data.push(value);
    ++n_elems;
    return true;
}
template<class T>
bool sparse_set::insert_or_assign(const sparse_set::key_t idx, T&& value){
    if(idx >= reserved_elems){
        extendToFit(idx+1);
    }
    else if(indices[idx]!=UNUSED){
        data[indices[idx]] = value;
        return false;
    }
    indices[idx] = n_elems;
    keys.push_back(idx);
    data.push(value);
    ++n_elems;
    return true;
}
template<class T, class... Args>
bool sparse_set::emplace(const sparse_set::key_t idx, Args&&... args){
    if(idx >= reserved_elems){
        extendToFit(idx+1);
    }
    else if(indices[idx]!=UNUSED){
        return false;
    }
    indices[idx] = n_elems;
    keys.push_back(idx);
    data.emplace(args);
    ++n_elems;
    return true;
}
template <class T>
bool sparse_set::erase(const sparse_set::key_t idx){
    if(idx >= reserved_elems || indices[idx]==UNUSED) return false;
    //swap data array
    data.swap_last_pop();
    //swap key array
    keys[indices[idx]] = keys[n_elems-1];
    //swap indice array
    indices[keys[n_elems-1]] = indices[idx];
    //mark erased element as unused
    indices[idx] = UNUSED;
    return true;
}
/*
template <class T>
void sparse_set::swap(sparse_set& other){

}
*/
template <class T>
T sparse_set::extract(const sparse_set::key_t idx){
    if(idx >= reserved_elems || indices[idx] == UNUSED){
        assert(false && "error: there is no valid element to return with this idx in call to extract<T>()");
        exit(EXIT_FAILURE);
    }
    //Copy value
    T extracted_elem = data.at(idx);
    if(!erase(idx)){
        assert(false && "error: no element was erased, but an element to be erased was created at the beginning of the function in call to extract<T>()");
        exit(EXIT_FAILURE);
    }
    return extracted_elem;
}
template <class T>
T& sparse_set::at(const sparse_set::key_t idx){
    if(idx >= reserved_elems || indices[idx] == UNUSED){
        assert(false && "error: there is no valid element to return with this idx in call to at<T>()");
        exit(EXIT_FAILURE);
    }
    return data.at(idx);

}
template <class T>
const T& sparse_set::at(const sparse_set::key_t idx) const{
    if(idx >= reserved_elems || indices[idx] == UNUSED){
        assert(false && "error: there is no valid element to return with this idx in call to at<T>()");
        exit(EXIT_FAILURE);
    }
    return data.at(idx);
}
template <typename T>
T& sparse_set::operator[](const sparse_set::key_t idx){
    //If the position is greater that the current reserved elements we create a new element at the specified position
    if(idx >= reserved_elems){
        if(!this.insert(idx,T())){
            assert(false && "error: a new element at idx position could not be created in call to operator[]<T>()");
            exit(EXIT_FAILURE);
        }
        // a new element was inserted, therefore we can return it
    }
    return this.at(idx);
}
template <typename T>
int sparse_set::count(const sparse_set::key_t idx){
    return indices[idx]==UNUSED ? 0 : 1;
}

template <typename T>
typename sparse_set::View<T>::iterator sparse_set::find(const sparse_set::key_t idx){
    if(idx >= reserved_elems || indices[idx]==UNUSED) return data.iter().end();
    return data.iter.index(idx);
}
template <typename T>
bool sparse_set::contains(const sparse_set::key_t idx){
    returns indices[idx]!=UNUSED;
}
template <typename T>
void sparse_set::extendToFit(sparse_set::key_t new_size){
    if(new_size < reserved_elems){
        assert(false && "error: new size less than current reserved_size in call to extendToFit<T>()");
        std::exit(EXIT_FAILURE);
    }

    int number_of_new_elems = new_size-reserved_elems ;
    data.reserve<T>(number_of_new_elems);
    //keys.resize(new_size);
    indices.resize(new_size);
    for(sparse_set::key_t i = reserved_elems; i < new_size; ++i){
        //keys[i] = UNUSED;
        indices[i] = UNUSED;
    }
    reserved_elems = new_size;
}

}
#endif