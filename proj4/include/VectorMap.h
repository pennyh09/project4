// Original line 1: Header guard: prevents this header from being included multiple times.
#ifndef VECTORMAP_H
// Original line 2: Defines the header-guard name.
#define VECTORMAP_H

// Original line 4: Imports the abstract CMap interface that this class implements.
#include "Map.h"
// Original line 5: Imports std::vector for the bucket storage.
#include <vector>
// Original line 6: Imports std::pair for each key/value entry.
#include <utility>
// Original line 7: Imports std::hash for converting keys into bucket indices.
#include <functional>

// Original line 9: K is the key type (a name); V is the value type (a numeric ID in this project).
template <typename K, typename V>
// Original line 10: CVectorMap inherits CMap and must implement all of its virtual methods.
class CVectorMap : public CMap<K, V> {
// Original line 11: The following fields are internal implementation details.
private:
    // Original line 12: Creates 16 buckets; each bucket is a vector of key/value pairs. Collisions share a bucket.
    std::vector<std::vector<std::pair<K, V>>> buckets{16};
    // Original line 13: Counts total stored key/value pairs, which is different from the number of buckets.
    std::size_t count = 0;
    // Original line 14: Rehash grows the table and redistributes all existing entries.
    void Rehash() {
    // Original line 15: Doubles the bucket count to reduce collisions as the map grows.
    std::size_t newSize = buckets.size() * 2;

    // Original line 17: Makes an empty table with twice as many buckets.
    std::vector<std::vector<std::pair<K, V>>> newBuckets(newSize);

    // Original line 19: Visits each old bucket.
    for (const auto& bucket : buckets) {
        // Original line 20: Visits each entry inside the current bucket.
        for (const auto& entry : bucket) {
            // Original line 21: Declares the new location for the entry in the expanded table.
            std::size_t newIndex =
                // Original line 22: Hashes the key and takes modulo newSize to choose its new bucket.
                std::hash<K>{}(entry.first) % newSize;

            // Original line 24: Adds the existing key/value pair to its new bucket.
            newBuckets[newIndex].push_back(entry);
        }
    }

    // Original line 28: Replaces the old buckets with the new buckets using move semantics.
    buckets = std::move(newBuckets);
}

// Original line 31: Public methods can be called by the rest of the project.
public:
    // Original line 32: Implements Size from CMap; const means this function does not change the map.
    std::size_t Size() const override {
        // Original line 33: Returns the number of key/value pairs, not the number of buckets.
        return count;
    }

    // Original line 36: Attempts to add a new key and its associated value.
    bool Add(const K& key, V val) override {
        // Original line 37: Computes the bucket index for this key using the hash modulo bucket count.
        std::size_t index = std::hash<K>{}(key) % buckets.size();

         // Original line 39: Checks all entries already in the chosen bucket for a duplicate key.
         for (const auto& entry : buckets[index]) {
            // Original line 40: Compares the stored key to the new key.
            if (entry.first == key) {
                // Original line 41: Rejects duplicates instead of overwriting existing values.
                return false;
            }
        }
        // Original line 44: Checks the future load factor. Rehash when the next insertion would exceed 75%.
        if ((count + 1.0) / buckets.size() > 0.75) {
        // Original line 45: Doubles and redistributes the buckets to keep collisions manageable.
        Rehash();
        // Original line 46: Recomputes the index because bucket count changed after rehash.
        index = std::hash<K>{}(key) % buckets.size();
}
        // Original line 48: Inserts the new key/value pair at the end of its bucket chain.
        buckets[index].push_back({key, val});
        // Original line 49: Increments the count because one entry was added.
        count++;

        // Original line 51: Returns true to indicate successful insertion.
        return true;

        }
           



    // Original line 58: Attempts to remove an entry with the given key.
    bool Remove(const K& key) override {
        // Original line 59: Finds the bucket where that key should be stored.
        std::size_t index = std::hash<K>{}(key) % buckets.size();
        // Original line 60: Creates a reference to the bucket, avoiding a copy and allowing erasure.
        auto& bucket = buckets[index];

        // Original line 62: Iterates over the entries in the selected bucket.
        for (std::size_t i = 0; i < bucket.size(); i++) {
            // Original line 63: Tests whether the current entry has the requested key.
            if (bucket[i].first == key) {
             // Original line 64: Erases the matching entry, shifting later entries within this bucket.
             bucket.erase(bucket.begin() + i);
                // Original line 65: Decrements the number of stored pairs.
                count--;
            // Original line 66: Reports that a matching entry was removed.
            return true;
        }
        }

        // Original line 70: Reports failure if the key was not found.
        return false;
    }
        
    

    // Original line 75: Attempts to find the key and writes its associated value into the output reference val.
    bool Find(const K& key, V& val) const override {
        // Original line 76: Computes the only bucket in which the requested key can appear.
        std::size_t index = std::hash<K>{}(key) % buckets.size();
        // Original line 77: Scans the bucket to handle possible hash collisions.
        for (const auto& entry : buckets[index]) {
            // Original line 78: Checks whether this entry is the requested key.
            if (entry.first == key) {
                // Original line 79: Copies the stored value to the caller-provided output parameter.
                val = entry.second;
                // Original line 80: Returns true because the key was found.
                return true;
            }       
        }
        // Original line 83: Returns false and leaves val unchanged if no entry matched.
        return false;
    }


    // Original line 87: Accepts a callback function and visits every stored key/value pair.
    void ForEach(typename CMap<K, V>::TEntityFunction fun) override {
        
      // Original line 89: Loops through every bucket in the hash table.
      for (const auto& bucket : buckets) {
        // Original line 90: Loops through each key/value entry inside that bucket.
        for (const auto& entry : bucket) {
            // Original line 91: Calls the callback with the key and value. The callback is used by FriendGroups.
            fun(entry.first, entry.second);
        }
    }
    }
  
// Original line 96: Ends the CVectorMap class declaration.
};

// Original line 98: Ends the header-guard block.
#endif