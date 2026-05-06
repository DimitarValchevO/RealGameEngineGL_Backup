#ifndef STRUCTS_HPP

#define STRUCTS_HPP

#include<unordered_map>
#include<unordered_set>

template<typename T>
struct ref_ptr
{
private:
    T* _ptr;
protected:

public:

    ref_ptr() : _ptr()
    {

    }

    ref_ptr(T& t)
    {
        _ptr = &t;
    }

    T& ref()
    {
        if (_ptr != nullptr)
            return *_ptr;
        else throw std::bad_exception();
    }

    void set(T& t)
    {
        _ptr = &t;
    }

    bool isValid()
    {
        return _ptr != nullptr;
    }
    //TODO
};

//?not? sure
template<typename K, typename T>
struct ArrayMap
{
private:

    std::unordered_map<K, int> keys;
    std::unordered_set<K> keyset;
    std::vector<T> values;

protected:

public:

    ArrayMap() = default;
    ArrayMap(const ArrayMap& array_map) = default;
    ArrayMap(ArrayMap&& array_map) = default;
    ArrayMap& operator=(const ArrayMap& array_map) = default;
    ArrayMap& operator=(ArrayMap&& array_map) = default;

    size_t size()
    {
        return values.size();
    }

    bool containsKey(const K& key)
    {
        return (keys.find(key) != keys.end());
    }

    bool insert(const K& key, const T& element)
    {
        if (containsKey(key)) return false;

        values.push_back(element);
        keys.emplace(key, values.size() - 1);
        keyset.emplace(key);

        return true;
    }

    template<typename ...Args>
    bool emplace(const K& key, Args&& ...args)
    {
        if (containsKey(key)) return false;

        values.emplace(args...);
        keys.emplace(key, values.size() - 1);
        keyset.emplace(key);

        return true;
    }

    bool remove(const K& key)
    {
        if (!containsKey(key)) return false;

        values.erase(values.begin() + keys[key]);

        for (auto& pair : keys)
        {
            if (pair.second > keys[key])
                pair.second--;
        }

        keys.erase(key);
        keyset.erase(key);

        return true;
    }

    T& operator[](const K& key)
    {
        return values[keys[key]];
    }

    const std::vector<T>& getValues()
    {
        return values;
    }

    const std::unordered_set<K>& getKeys()
    {
        return keyset;
    }

    void clear()
    {
        values.clear();
        keys.clear();
    }

};

#endif // !STRUCTS_HPP