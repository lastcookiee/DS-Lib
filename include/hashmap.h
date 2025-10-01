#ifndef HASHMAP_H
#define HASHMAP_H

#include <stdexcept>
#include <iostream>
#include <functional>
#include <vector>
#include <list>
#include <iomanip>

namespace DSLib
{

    /**
     * @brief Generic HashMap implementation with collision handling via chaining
     * @tparam K Type of keys (must be hashable)
     * @tparam V Type of values
     *
     * Features:
     * - Collision handling via separate chaining (linked lists)
     * - Dynamic resizing to maintain load factor
     * - Template-based for type safety
     * - Custom hash function support
     * - Iterator support for key-value pairs
     */
    template <typename K, typename V>
    class HashMap
    {
    public:
        /**
         * @brief Key-value pair structure
         */
        struct KeyValuePair
        {
            K key;
            V value;

            KeyValuePair(const K &k, const V &v) : key(k), value(v) {}

            bool operator==(const KeyValuePair &other) const
            {
                return key == other.key;
            }
        };

    private:
        using Bucket = std::list<KeyValuePair>;
        using BucketArray = std::vector<Bucket>;

        BucketArray buckets; // Array of buckets (chaining)
        int count;           // Number of key-value pairs
        int bucketCount;     // Number of buckets
        std::hash<K> hasher; // Hash function

        static const int INITIAL_BUCKET_COUNT = 16;
        static const double MAX_LOAD_FACTOR;
        static const int RESIZE_FACTOR = 2;

        /**
         * @brief Calculate hash value for a key
         */
        size_t hash(const K &key) const
        {
            return hasher(key) % bucketCount;
        }

        /**
         * @brief Resize the hash table when load factor exceeds threshold
         */
        void resize()
        {
            int oldBucketCount = bucketCount;
            BucketArray oldBuckets = std::move(buckets);

            bucketCount *= RESIZE_FACTOR;
            buckets = BucketArray(bucketCount);
            count = 0;

            // Rehash all existing key-value pairs
            for (int i = 0; i < oldBucketCount; ++i)
            {
                for (const auto &pair : oldBuckets[i])
                {
                    put(pair.key, pair.value);
                }
            }
        }

        /**
         * @brief Check if resizing is needed
         */
        bool needsResize() const
        {
            return static_cast<double>(count) / bucketCount > MAX_LOAD_FACTOR;
        }

    public:
        /**
         * @brief Default constructor
         */
        HashMap() : buckets(INITIAL_BUCKET_COUNT), count(0), bucketCount(INITIAL_BUCKET_COUNT) {}

        /**
         * @brief Constructor with initial bucket count
         * @param initialBucketCount Initial number of buckets
         */
        explicit HashMap(int initialBucketCount)
            : buckets(initialBucketCount), count(0), bucketCount(initialBucketCount)
        {
            if (initialBucketCount <= 0)
            {
                throw std::invalid_argument("Initial bucket count must be positive");
            }
        }

        /**
         * @brief Copy constructor
         */
        HashMap(const HashMap &other)
            : buckets(other.buckets), count(other.count), bucketCount(other.bucketCount) {}

        /**
         * @brief Assignment operator
         */
        HashMap &operator=(const HashMap &other)
        {
            if (this != &other)
            {
                buckets = other.buckets;
                count = other.count;
                bucketCount = other.bucketCount;
            }
            return *this;
        }

        /**
         * @brief Insert or update a key-value pair
         * @param key Key to insert/update
         * @param value Value to associate with the key
         * @complexity O(1) average, O(n) worst case
         */
        void put(const K &key, const V &value)
        {
            size_t index = hash(key);
            Bucket &bucket = buckets[index];

            // Check if key already exists
            for (auto &pair : bucket)
            {
                if (pair.key == key)
                {
                    pair.value = value; // Update existing value
                    return;
                }
            }

            // Add new key-value pair
            bucket.emplace_back(key, value);
            count++;

            // Resize if load factor is too high
            if (needsResize())
            {
                resize();
            }
        }

        /**
         * @brief Get value associated with a key
         * @param key Key to look up
         * @return Reference to the value
         * @throws std::out_of_range if key is not found
         * @complexity O(1) average, O(n) worst case
         */
        V &get(const K &key)
        {
            size_t index = hash(key);
            Bucket &bucket = buckets[index];

            for (auto &pair : bucket)
            {
                if (pair.key == key)
                {
                    return pair.value;
                }
            }

            throw std::out_of_range("Key not found in HashMap");
        }

        /**
         * @brief Get value associated with a key (const version)
         * @param key Key to look up
         * @return Const reference to the value
         * @throws std::out_of_range if key is not found
         * @complexity O(1) average, O(n) worst case
         */
        const V &get(const K &key) const
        {
            size_t index = hash(key);
            const Bucket &bucket = buckets[index];

            for (const auto &pair : bucket)
            {
                if (pair.key == key)
                {
                    return pair.value;
                }
            }

            throw std::out_of_range("Key not found in HashMap");
        }

        /**
         * @brief Overloaded subscript operator for easy access
         * @param key Key to access
         * @return Reference to the value (creates entry if key doesn't exist)
         * @complexity O(1) average, O(n) worst case
         */
        V &operator[](const K &key)
        {
            size_t index = hash(key);
            Bucket &bucket = buckets[index];

            // Check if key already exists
            for (auto &pair : bucket)
            {
                if (pair.key == key)
                {
                    return pair.value;
                }
            }

            // Create new entry with default value
            bucket.emplace_back(key, V{});
            count++;

            // Resize if load factor is too high
            if (needsResize())
            {
                resize();
                // Recalculate index after resize
                index = hash(key);
                Bucket &newBucket = buckets[index];
                for (auto &pair : newBucket)
                {
                    if (pair.key == key)
                    {
                        return pair.value;
                    }
                }
            }

            return buckets[index].back().value;
        }

        /**
         * @brief Check if a key exists in the HashMap
         * @param key Key to check
         * @return true if key exists, false otherwise
         * @complexity O(1) average, O(n) worst case
         */
        bool containsKey(const K &key) const
        {
            size_t index = hash(key);
            const Bucket &bucket = buckets[index];

            for (const auto &pair : bucket)
            {
                if (pair.key == key)
                {
                    return true;
                }
            }

            return false;
        }

        /**
         * @brief Remove a key-value pair from the HashMap
         * @param key Key to remove
         * @return true if key was found and removed, false otherwise
         * @complexity O(1) average, O(n) worst case
         */
        bool remove(const K &key)
        {
            size_t index = hash(key);
            Bucket &bucket = buckets[index];

            auto it = bucket.begin();
            while (it != bucket.end())
            {
                if (it->key == key)
                {
                    bucket.erase(it);
                    count--;
                    return true;
                }
                ++it;
            }

            return false; // Key not found
        }

        /**
         * @brief Get all keys in the HashMap
         * @return Vector containing all keys
         * @complexity O(n)
         */
        std::vector<K> getKeys() const
        {
            std::vector<K> keys;
            keys.reserve(count);

            for (const auto &bucket : buckets)
            {
                for (const auto &pair : bucket)
                {
                    keys.push_back(pair.key);
                }
            }

            return keys;
        }

        /**
         * @brief Get all values in the HashMap
         * @return Vector containing all values
         * @complexity O(n)
         */
        std::vector<V> getValues() const
        {
            std::vector<V> values;
            values.reserve(count);

            for (const auto &bucket : buckets)
            {
                for (const auto &pair : bucket)
                {
                    values.push_back(pair.value);
                }
            }

            return values;
        }

        /**
         * @brief Check if the HashMap is empty
         * @return true if HashMap is empty, false otherwise
         * @complexity O(1)
         */
        bool isEmpty() const
        {
            return count == 0;
        }

        /**
         * @brief Get the number of key-value pairs in the HashMap
         * @return Number of key-value pairs
         * @complexity O(1)
         */
        int size() const
        {
            return count;
        }

        /**
         * @brief Get the number of buckets in the HashMap
         * @return Number of buckets
         * @complexity O(1)
         */
        int getBucketCount() const
        {
            return bucketCount;
        }

        /**
         * @brief Get the current load factor
         * @return Load factor (count / bucketCount)
         * @complexity O(1)
         */
        double getLoadFactor() const
        {
            return static_cast<double>(count) / bucketCount;
        }

        /**
         * @brief Clear all key-value pairs from the HashMap
         * @complexity O(n)
         */
        void clear()
        {
            for (auto &bucket : buckets)
            {
                bucket.clear();
            }
            count = 0;
        }

        /**
         * @brief Apply a function to each key-value pair
         * @param func Function to apply
         * @complexity O(n)
         */
        void forEach(std::function<void(const K &, V &)> func)
        {
            for (auto &bucket : buckets)
            {
                for (auto &pair : bucket)
                {
                    func(pair.key, pair.value);
                }
            }
        }

        /**
         * @brief Apply a function to each key-value pair (const version)
         * @param func Function to apply
         * @complexity O(n)
         */
        void forEach(std::function<void(const K &, const V &)> func) const
        {
            for (const auto &bucket : buckets)
            {
                for (const auto &pair : bucket)
                {
                    func(pair.key, pair.value);
                }
            }
        }

        /**
         * @brief Display HashMap contents (for debugging)
         * @param os Output stream
         */
        void display(std::ostream &os = std::cout) const
        {
            os << "HashMap: ";
            if (isEmpty())
            {
                os << "[empty]";
            }
            else
            {
                os << "{";
                bool first = true;
                forEach([&os, &first](const K &key, const V &value)
                        {
                if (!first) os << ", ";
                os << key << ": " << value;
                first = false; });
                os << "}";
            }
            os << " (size: " << count << ", buckets: " << bucketCount
               << ", load factor: " << std::fixed << std::setprecision(2) << getLoadFactor() << ")" << std::endl;
        }

        /**
         * @brief Display bucket statistics (for debugging)
         * @param os Output stream
         */
        void displayBucketStats(std::ostream &os = std::cout) const
        {
            os << "Bucket Statistics:" << std::endl;
            os << "Total buckets: " << bucketCount << std::endl;
            os << "Total items: " << count << std::endl;
            os << "Load factor: " << std::fixed << std::setprecision(2) << getLoadFactor() << std::endl;

            int emptyBuckets = 0;
            int maxBucketSize = 0;

            for (int i = 0; i < bucketCount; ++i)
            {
                int bucketSize = buckets[i].size();
                if (bucketSize == 0)
                {
                    emptyBuckets++;
                }
                if (bucketSize > maxBucketSize)
                {
                    maxBucketSize = bucketSize;
                }

                if (bucketSize > 0)
                {
                    os << "Bucket " << i << ": " << bucketSize << " items" << std::endl;
                }
            }

            os << "Empty buckets: " << emptyBuckets << std::endl;
            os << "Max bucket size: " << maxBucketSize << std::endl;
        }

        /**
         * @brief Overloaded stream insertion operator
         */
        friend std::ostream &operator<<(std::ostream &os, const HashMap<K, V> &map)
        {
            map.display(os);
            return os;
        }

        /**
         * @brief Iterator class for traversing the HashMap
         */
        class Iterator
        {
        private:
            const HashMap<K, V> *map;
            int bucketIndex;
            typename Bucket::const_iterator bucketIterator;

            void findNextValidPosition()
            {
                while (bucketIndex < map->bucketCount)
                {
                    if (bucketIterator != map->buckets[bucketIndex].end())
                    {
                        return; // Found valid position
                    }

                    // Move to next bucket
                    bucketIndex++;
                    if (bucketIndex < map->bucketCount)
                    {
                        bucketIterator = map->buckets[bucketIndex].begin();
                    }
                }
            }

        public:
            Iterator(const HashMap<K, V> *m, int bucket, typename Bucket::const_iterator it)
                : map(m), bucketIndex(bucket), bucketIterator(it)
            {
                findNextValidPosition();
            }

            const KeyValuePair &operator*() const
            {
                return *bucketIterator;
            }

            const KeyValuePair *operator->() const
            {
                return &(*bucketIterator);
            }

            Iterator &operator++()
            {
                ++bucketIterator;
                findNextValidPosition();
                return *this;
            }

            Iterator operator++(int)
            {
                Iterator temp = *this;
                ++(*this);
                return temp;
            }

            bool operator==(const Iterator &other) const
            {
                return map == other.map && bucketIndex == other.bucketIndex &&
                       (bucketIndex >= map->bucketCount || bucketIterator == other.bucketIterator);
            }

            bool operator!=(const Iterator &other) const
            {
                return !(*this == other);
            }
        };

        /**
         * @brief Get iterator to the beginning of the HashMap
         */
        Iterator begin() const
        {
            return Iterator(this, 0, buckets[0].begin());
        }

        /**
         * @brief Get iterator to the end of the HashMap
         */
        Iterator end() const
        {
            return Iterator(this, bucketCount, typename Bucket::const_iterator{});
        }
    };

    // Static member definition
    template <typename K, typename V>
    const double HashMap<K, V>::MAX_LOAD_FACTOR = 0.75;

} // namespace DSLib

#endif // HASHMAP_H