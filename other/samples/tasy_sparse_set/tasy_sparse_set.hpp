#ifndef TASY_SPARSE_SET
#define TASY_SPARSE_SET

#include <cstdlib>
//#include <memory>
#include <utility>
#include <iterator>
#include <vector>
#include <utility>
#include "../tasy_any_vector/tasy_any_vector.hpp"

namespace tasy{
// XXX: maybe rename to any_sparse_set? since it is type erased like any_vector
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
     * Its values can contain trash memory. The last element with valid data is (data.used_size-1)
     */
    std::vector<key_t> keys{};
    /**
     * Extend the capacity of this structure to hold totalCapacity elements
     * Asserts that newTotalCapacity is greater than data.allocation_size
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
    template <typename T>
    struct view {
        using sparse_set_ref = std::conditional_t<
            std::is_const_v<T>,
            const sparse_set&,
            sparse_set&
        >;
        sparse_set_ref set;
        using iterator = T *;
        using const_iterator = const T *;
        
        iterator begin();
        iterator end();

        const_iterator begin() const;
        const_iterator end() const;
    };

    // template <typename T>
    // struct view_key {
    //     using sparse_set_ref = std::conditional_t<
    //         std::is_const_v<T>,
    //         const sparse_set&,
    //         sparse_set&
    //     >;
    //     sparse_set_ref set;
    //     using iterator = T *;
    //     using const_iterator = const T *;

    //     iterator begin();
    //     iterator end();

    //     const_iterator begin() const;
    //     const_iterator end() const;
    // };
    
    template<typename T>
    view<T> iter();
    template<typename T>
    view<const T> iter() const;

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
    bool empty(){return data.used_size==0;}
    /**
     * Returns number of existing elements in this container
     */
    size_t size(){return data.used_size; }
    /**
     * Returns total number of elements that this container could hold
     */
    size_t max_size(){return size_t{0};}

    //MODIFIERS---------------------------------------------------
    /**
     * Erase all elements from the container
     * After this call, size() returns zero.
     **/
    template<typename T>
    void clear();
    /**
     * Insert element if its not already contained, otherwise does nothing
     * Returns a pair consisting of an iterator to the inserted element (or to the element that prevented the insertion) and a bool value set to true if and only if the insertion took place.
    **/
    template<class T>
    std::pair<typename view<T>::iterator,bool> insert(const sparse_set::key_t key, T&& value);
    /**
     * If there was already an element at position key assigns value to that element
     * Otherwise inserts the element as if by insert
     * Returns true if the insertion took place and false if the assignment took place. The iterator component is pointing at the element that was inserted or updated.
     */
    template<class T>
    std::pair<typename view<T>::iterator,bool> insert_or_assign(const sparse_set::key_t key, T&& value);

    /**
     * Inserts a new element into the container constructed in place with the given args only if there is no element with the key in the container. Otherwise does nothing
     * The constructor of the element is called with the arguments given in args
     * Returns a pair consisting of an iterator to the inserted element (or to the element that prevented the insertion) and a bool value set to true if and only if the insertion took place.
     */
    template<class T, class... Args>
    std::pair<typename view<T>::iterator,bool>  emplace(const sparse_set::key_t key, Args&&... args);

    /**
     * Remove element with index key from container. This does not call its destructor.
     * Returns true if the element was erased, false if there was not an element to erase with that key
     */
    template <class T>
    bool erase(const sparse_set::key_t key);

    /**
     * Exchanges the contents of the container with those of other. Does not invoke any move, copy, or swap operations on individual elements.
     */
    /*
    template <class T>
    void swap(sparse_set& other);
    */
    /**
     * Eliminates from the container element in position key and returns it
     */
    template <class T>
    T extract(const sparse_set::key_t key);

    // Does it make sense to merge two sparseSets?
    //void merge(sparse_set& other);

    /** 
     * Returns a reference to the value of the element with specified key. 
     * If no such element exists, an exception of type std::out_of_range is thrown.
    */
    template <class T>
    T& at(const sparse_set::key_t key);
    /** 
     * Returns a reference to the value of the element with specified key. 
     * If no such element exists, an exception of type std::out_of_range is thrown.
    */
    template <class T>
    const T& at(const sparse_set::key_t key) const;

    /**
     * Returns a reference to the value stored in index key, performing an insertion if such key does not already exist
     */
    template <typename T>
    T& operator[](const sparse_set::key_t key);

    /**
     * Returns the number of elements with key that compares equal to the specified argument key, which is either ​0​ or 1 since this container does not allow duplicates.
     */
    template <typename T>
    int count(const sparse_set::key_t key);

    /**
     * Finds an element with index equal to key and returns its iterator
     * If the element in that key does not exist or the index is greater than the number of elements this function returns sparse_set.end()
     */
    template <typename T>
    typename sparse_set::view<T>::iterator find(const key_t key);

    /**
     * returns key of given iterator
     */
    template <typename T>
    key_t getKey(typename sparse_set::view<T>::iterator);

    /**
     * Returns true if an element with the given key exists in the container
     */
    template <typename T>
    bool contains(const key_t key);
};

template <typename T>
sparse_set::view<T>::iterator sparse_set::view<T>::begin() {
    return set.data.template iter<T>().begin();
}
template <typename T>
sparse_set::view<T>::iterator sparse_set::view<T>::end() {
    return set.data.template iter<T>().end();
}

template <typename T>
sparse_set::view<T>::const_iterator sparse_set::view<T>::begin() const {
    return set.data.template iter<T>().begin();
}
template <typename T>
sparse_set::view<T>::const_iterator sparse_set::view<T>::end() const {
    return set.data.template iter<T>().end();
}

template <class T>
inline sparse_set::view<T> sparse_set::iter() {
    return view<T>{*this};
}
template <class T>
inline sparse_set::view<const T> sparse_set::iter() const {
    return view<const T>{*this};
}

// METHOD DECLARATION-----------------------------------------------------------------
template <typename T>
void sparse_set::clear(){
    data.clear<T>();
    indices.clear();
    keys.clear();
    data.allocation_size = 0;
    data.used_size = 0;
}


template<class T>
std::pair<typename sparse_set::view<T>::iterator,bool> sparse_set::insert(const sparse_set::key_t key, T&& value){
    if(key >= data.allocation_size){
        extendToFit<T>(key+1);
    }
    else if(indices[key]!=UNUSED){
        return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,false);
    }
    indices[key] = data.used_size;
    keys.push_back(key);
    data.push<T>(value);
    return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,true);
}
template<class T>
std::pair<typename sparse_set::view<T>::iterator,bool> sparse_set::insert_or_assign(const sparse_set::key_t key, T&& value){
    if(key >= data.allocation_size){
        extendToFit<T>(key+1);
    }
    else if(indices[key]!=UNUSED){
        data.at<T>(indices[key]) = value;
        return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,false);
    }
    indices[key] = data.used_size;
    keys.push_back(key);
    data.push<T>(value);
    return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,true);
}
template<class T, class... Args>
std::pair<typename sparse_set::view<T>::iterator,bool> sparse_set::emplace(const sparse_set::key_t key, Args&&... args){
    if(key >= data.allocation_size){
        extendToFit<T>(key+1);
    }
    else if(indices[key]!=UNUSED){
        return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,false);
    }
    indices[key] = data.used_size;
    keys.push_back(key);
    data.emplace<T>(std::forward<Args>(args)...);
    return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,true);
}
template <class T>
bool sparse_set::erase(const sparse_set::key_t key){
    if(key >= data.allocation_size || indices[key]==UNUSED) return false;
    //swap data array
    data.swap_last_pop<T>(indices[key]);
    //swap key array
    keys[indices[key]] = keys[data.used_size];
    //swap indice array
    indices[keys[data.used_size]] = indices[key];
    //mark erased element as unused
    indices[key] = UNUSED;
    return true;
}
/*
template <class T>
void sparse_set::swap(sparse_set& other){

}
*/
template <class T>
T sparse_set::extract(const sparse_set::key_t key){
    if(key >= data.allocation_size || indices[key] == UNUSED){
        assert(false && "error: there is no valid element to return with this key in call to extract<T>()");
        exit(EXIT_FAILURE);
    }
    //Copy value
    T extracted_elem = data.at<T>(key);
    if(!erase<T>(key)){
        assert(false && "error: no element was erased, but an element to be erased was created at the beginning of the function in call to extract<T>()");
        exit(EXIT_FAILURE);
    }
    return extracted_elem;
}
template <class T>
T& sparse_set::at(const sparse_set::key_t key){
    if(key >= data.allocation_size || indices[key] == UNUSED){
        assert(false && "error: there is no valid element to return with this key in call to at<T>()");
        exit(EXIT_FAILURE);
    }
    return data.at<T>(key);

}
template <class T>
const T& sparse_set::at(const sparse_set::key_t key) const{
    if(key >= data.allocation_size || indices[key] == UNUSED){
        assert(false && "error: there is no valid element to return with this key in call to at<T>()");
        exit(EXIT_FAILURE);
    }
    return data.at<T>(key);
}
template <typename T>
T& sparse_set::operator[](const sparse_set::key_t key){
    //If the position is greater that the current reserved elements we create a new element at the specified position
    if(key >= data.allocation_size){
        if(!this->insert<T>(key,T())){
            assert(false && "error: a new element at key position could not be created in call to operator[]<T>()");
            exit(EXIT_FAILURE);
        }
        // a new element was inserted, therefore we can return it
    }
    return this->at<T>(key);
}
template <typename T>
int sparse_set::count(const sparse_set::key_t key){
    return indices[key]==UNUSED ? 0 : 1;
}

template <typename T>
typename sparse_set::view<T>::iterator sparse_set::find(const sparse_set::key_t key){
    if(key >= data.allocation_size || indices[key]==UNUSED) return data.template iter<T>().end();
    return std::next(data.template iter<T>().begin(), indices[key]);
}

template <typename T>
sparse_set::key_t sparse_set::getKey(typename sparse_set::view<T>::iterator it){
    return key_t{std::distance(data.template iter<T>().begin(), it)};
}

template <typename T>
bool sparse_set::contains(const sparse_set::key_t key){
    return indices[key]!=UNUSED;
}
template <typename T>
void sparse_set::extendToFit(sparse_set::key_t new_size){
    if(new_size < data.allocation_size){
        assert(false && "error: new size less than current reserved_size in call to extendToFit<T>()");
        std::exit(EXIT_FAILURE);
    }

    tasy::sparse_set::key_t number_of_new_elems = new_size-data.allocation_size;
    //keys.resize(new_size);
    indices.resize(new_size);
    for(sparse_set::key_t i = data.allocation_size; i < new_size; ++i){
        //keys[i] = UNUSED;
        indices[i] = UNUSED;
    }
    data.reserve<T>(number_of_new_elems);
}

template <typename T>
inline sparse_set::sparse_set(const std::size_t initialSize, const T &defaultValue) {
    (void)initialSize;
    (void)defaultValue;
    assert(false && "unimplemented: // TODO: constructor with initial size and default value in call to sparse_set::sparse_set<T>()");
    std::exit(EXIT_FAILURE);
}
template <typename T>
inline sparse_set::sparse_set(std::initializer_list<T> initList) {
    (void)initList;
    assert(false && "unimplemented: // TODO: constructor with initializer list in call to sparse_set::sparse_set<T>()");
    std::exit(EXIT_FAILURE);
}
}
#endif