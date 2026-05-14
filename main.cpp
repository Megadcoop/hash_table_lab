#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

class HashTable {
private:
    vector<list<pair<string, int>>> table;
    int currentSize;
    int capacity;
    int collisionCount;

    // Part 2: Polynomial rolling hash function
    int hashFunction(const string& key) const {
        const int prime = 31;
        long long hash = 0;
        for (char c : key) {
            hash = (hash * prime + c) % capacity;
        }
        return static_cast<int>(hash % capacity);
    }

    // Part 4: Dynamic Resizing
    void rehash() {
        int oldCapacity = capacity;
        auto oldTable = table;
        
        capacity *= 2;
        table.assign(capacity, list<pair<string, int>>());
        currentSize = 0;
        collisionCount = 0;

        for (int i = 0; i < oldCapacity; ++i) {
            for (auto const& entry : oldTable[i]) {
                insert(entry.first, entry.second);
            }
        }
    }

public:
    // Part 1: Constructor
    HashTable(int size = 11) : currentSize(0), capacity(size), collisionCount(0) {
        table.resize(capacity);
    }

    // Public Getters for Testing/Analysis
    int getCapacity() const { return capacity; }
    int size() const { return currentSize; }
    int getCollisions() const { return collisionCount; }
    double loadFactor() const { return static_cast<double>(currentSize) / capacity; }
    
    int getMaxBucketSize() const {
        size_t maxLen = 0;
        for (const auto& bucket : table) maxLen = max(maxLen, bucket.size());
        return static_cast<int>(maxLen);
    }

    // Part 3: Insertion & Collision Handling
    void insert(const string& key, int value) {
        if (loadFactor() > 0.75) rehash();
        
        int index = hashFunction(key);
        for (auto& entry : table[index]) {
            if (entry.first == key) {
                entry.second = value;
                return;
            }
        }
        if (!table[index].empty()) collisionCount++;
        
        table[index].push_back({key, value});
        currentSize++;
    }

    // Part 3: Search and Remove Operations
    bool remove(const string& key) {
        int index = hashFunction(key);
        for (auto it = table[index].begin(); it != table[index].end(); ++it) {
            if (it->first == key) {
                table[index].erase(it);
                currentSize--;
                return true;
            }
        }
        return false;
    }

    int search(const string& key) const {
        int index = hashFunction(key);
        for (auto const& entry : table[index]) {
            if (entry.first == key) return entry.second;
        }
        return -1;
    }

    // Helper for Part 6 tests
    void reset(int size = 11) {
        capacity = size;
        table.assign(capacity, list<pair<string, int>>());
        currentSize = 0;
        collisionCount = 0;
    }
};

// Part 6: Experimental Analysis Helper
void runTest(HashTable& ht, const string& testName, const vector<string>& keys) {
    ht.reset();
    for (int i = 0; i < keys.size(); ++i) ht.insert(keys[i], i);

    cout << "--- " << testName << " ---" << endl;
    cout << "Total Collisions:    " << ht.getCollisions() << endl;
    cout << "Max Bucket Size:     " << ht.getMaxBucketSize() << endl;
    cout << "Avg Bucket Length:   " << fixed << setprecision(2) << ht.loadFactor() << endl << endl;
}

int main() {
    HashTable ht(11);

    // Part 5: Testing Program (100 word insertion)
    for (int i = 1; i <= 100; i++) { 
        string key = "word" + to_string(i); 
        ht.insert(key, i); 
    }

    cout << "--- Part 5: 100 Word Test Results ---" << endl;
    cout << "Table capacity:    " << ht.getCapacity() << endl;
    cout << "Number of elements: " << ht.size() << endl;
    cout << "Load factor:       " << fixed << setprecision(2) << ht.loadFactor() << endl;
    cout << "Total collisions:  " << ht.getCollisions() << endl;

    cout << "\nSearching for 'word50': " << ht.search("word50") << " (Expected: 50)" << endl;
    ht.remove("word50");
    cout << "After removal, 'word50' search: " << ht.search("word50") << " (Expected: -1)\n" << endl;

    // Part 6: Experimental Analysis
    const int NUM_KEYS = 100;
    
    vector<string> randKeys;
    for(int i=0; i<NUM_KEYS; ++i) randKeys.push_back("rand_" + to_string(rand()));
    runTest(ht, "Part 6.1: Random Strings", randKeys);

    vector<string> seqKeys;
    for(int i=0; i<NUM_KEYS; ++i) seqKeys.push_back("student" + to_string(i));
    runTest(ht, "Part 6.2: Sequential Keys", seqKeys);

    vector<string> prefixKeys;
    for(int i=0; i<NUM_KEYS; ++i) {
        string num = to_string(i);
        while(num.length() < 4) num = "0" + num;
        prefixKeys.push_back("data_" + num);
    }
    runTest(ht, "Part 6.3: Same Prefix Keys", prefixKeys);

    return 0;
}